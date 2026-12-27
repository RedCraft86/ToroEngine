// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserInterface/Elements/ToroRichTextBlock.h"
#include "UserInterface/Styles/ToroRichTextDecorator.h"
#include "UserInterface/Styles/ToroTextStyles.h"
#include "Framework/Text/RichTextLayoutMarshaller.h"
#include "Framework/Text/ISlateRunRenderer.h"
#include "Framework/Text/SlateTextLayout.h"
#include "Framework/Text/TextRunRenderer.h"
#include "Internationalization/Regex.h"
#include "Widgets/Text/SRichTextBlock.h"
#include "Widgets/Text/STextScroller.h"
#include "ThirdParty/RobAccess.h"
#include "CommonTextBlock.h"
#include "Types/SlateEnums.h"
#include "Types/ReflectionMetadata.h"
#include "Types/WidgetActiveTimerDelegate.h"
#include "Rendering/DrawElementTextOverflowArgs.h"
#include "Rendering/DrawElements.h"
#include "Math/UnrealMathUtility.h"
#include "Misc/CString.h"
#include "Layout/Clipping.h"
#include "Styling/SlateStyle.h"

/**
 * Shared by the marshaller, layout, renderer, and widget timer. The timer owns the moving cursor.
 */
struct FToroRichTextRevealState final
{
	/**
	 * Geometry for one visual row after wrapping, including the space reserved by ruby widgets.
	 */
	struct FRow
	{
		float Left;
		float Width;
		float StartDistance; // Combined width of all preceding visual rows, in Slate units.
	};

	/**
	 * A pause collected during parsing, before Slate knows where the text will wrap.
	 */
	struct FModelPause
	{
		int32 Offset;
		int32 LineIdx;
		float Seconds;
	};

	/**
	 * The same pause mapped to a distance the timer can compare against the wipe cursor.
	 */
	struct FPause
	{
		float Seconds;
		float Distance;
	};

	bool bPrinting = false;
	bool bLayoutReady = false;
	float VisibleDist = 0.0f;
	float TotalDist = 0.0f;
	float PauseRemaining = 0.0f;
	int32 NextPauseIdx = 0;
	TArray<FPause> Pauses;
	TArray<FModelPause> ModelPauses;
	// Keyed by model line index and the wrapped row's starting text offset.
	TMap<FIntPoint, FRow> Rows;
};

namespace
{
	/**
	 * Translates pause syntax into parser-recognized tags and intercepts them before they become runs.
	 */
	class FToroRichTextMarshaller final : public FRichTextLayoutMarshaller
	{
	public:

		FToroRichTextMarshaller(TSharedPtr<IRichTextMarkupParser> InParser, TSharedPtr<IRichTextMarkupWriter> InWriter,
			TArray<TSharedRef<ITextDecorator>>&& InDecorators, const ISlateStyle* InStyleSet,
			const TSharedRef<FToroRichTextRevealState>& InState)
			: FRichTextLayoutMarshaller(MoveTemp(InParser), MoveTemp(InWriter), MoveTemp(InDecorators), InStyleSet)
			, State(InState)
		{}

	private:

		static inline const FString PauseTag = TEXT("interject-pause");
		static inline const FString PauseParam = TEXT("seconds");

		TSharedRef<FToroRichTextRevealState> State;

		static bool IsValidWait(float Seconds)
		{
			return FMath::IsFinite(Seconds) && Seconds >= 0.1f;
		}

		virtual void SetText(const FString& SourceString, FTextLayout& TextLayout) override
		{
			State->ModelPauses.Reset();

			// Skip complete rich-text elements and rewrite only standalone pause markers.
			// Markers inside span content or attribute values stay literal.
			static const FRegexPattern Pattern(TEXT(
				"<[\\w.-]+(?: [\\w.-]+=\"[^\"]*\")*(?:/>|>[^\\r\\n]*?</>)|<p:([^<>\\r\\n]*)>"
			));

			FRegexMatcher Matcher(Pattern, SourceString);

			FString Markup;
			int32 LastEnd = 0;
			while (Matcher.FindNext())
			{
				if (Matcher.GetCaptureGroupBeginning(1) == INDEX_NONE)
				{
					continue;
				}

				// Consume the marker even when its payload does not specify a valid wait.
				Markup += SourceString.Mid(LastEnd, Matcher.GetMatchBeginning() - LastEnd);
				LastEnd = Matcher.GetMatchEnding();

				const FString TimeStr = Matcher.GetCaptureGroup(1).TrimStartAndEnd();
				if (TimeStr.IsNumeric() && IsValidWait(FCString::Atof(*TimeStr)))
				{
					Markup += FString::Printf(TEXT("<%s %s=\"%s\"/>"), *PauseTag, *PauseParam, *TimeStr);
				}
			}

			if (LastEnd == 0)
			{
				FRichTextLayoutMarshaller::SetText(SourceString, TextLayout);
				return;
			}

			Markup += SourceString.Mid(LastEnd);
			FRichTextLayoutMarshaller::SetText(Markup, TextLayout);
		}

		virtual void AppendRunsForText(int32 LineIndex, const FTextRunParseResults& TextRun,
			const FString& ProcString, const FTextBlockStyle& TextStyle, const TSharedRef<FString>& InOutModelText,
			FTextLayout& TextLayout, TArray<TSharedRef<IRun>>& Runs, TArray<FTextLineHighlight>& LineHighlights,
			TMap<const FTextBlockStyle*, TSharedPtr<FSlateTextUnderlineLineHighlighter>>& Underlines,
			TMap<const FTextBlockStyle*, TSharedPtr<FSlateTextStrikeLineHighlighter>>& Strikes) override
		{
			if (TextRun.Name == PauseTag)
			{
				if (const FTextRange* Range = TextRun.MetaData.Find(PauseParam))
				{
					if (!State->bPrinting)
					{
						return;
					}

					const float Seconds = FCString::Atof(*ProcString.Mid(Range->BeginIndex, Range->Len()));
					if (IsValidWait(Seconds))
					{
						// Capture the current model offset without adding a run or taking up layout space.
						State->ModelPauses.Add({InOutModelText->Len(), LineIndex, Seconds});
					}
					return;
				}
			}

			FRichTextLayoutMarshaller::AppendRunsForText(LineIndex, TextRun, ProcString, TextStyle,
				InOutModelText, TextLayout, Runs, LineHighlights, Underlines, Strikes
			);
		}
	};

	/**
	 * Controls which parts of the existing layout paint as the wipe advances.
	 */
	class FToroRichTextRenderer final : public ISlateRunRenderer
	{
	public:

		FToroRichTextRenderer(const TSharedRef<FToroRichTextRevealState>& InState)
			: State(InState)
		{}

	private:

		TSharedRef<FToroRichTextRevealState> State;

		virtual int32 OnPaint(const FPaintArgs& Args, const FTextLayout::FLineView& Line,
			const TSharedRef<ISlateRun>& Run, const TSharedRef<ILayoutBlock>& Block, const FTextBlockStyle& TextStyle,
			const FGeometry& Geometry, const FSlateRect& CullingRect, FSlateWindowElementList& DrawElements,
			int32 LayerId, const FWidgetStyle& WidgetStyle, bool bParentEnabled) const override
		{
			const FTextArgs TextArgs(
				Line, Block, TextStyle, ETextOverflowPolicy::Clip, ETextOverflowDirection::NoOverflow
			);

			if (!State->bPrinting)
			{
				return Run->OnPaint(
					Args, TextArgs, Geometry, CullingRect, DrawElements, LayerId, WidgetStyle, bParentEnabled
				);
			}

			const FToroRichTextRevealState::FRow* Row = State->Rows.Find(
				FIntPoint(Line.ModelIndex, Line.Range.BeginIndex));
			if (!Row || State->VisibleDist <= Row->StartDistance)
			{
				return LayerId;
			}

			const float RevealedWidth = State->VisibleDist - Row->StartDistance;
			if (RevealedWidth >= Row->Width)
			{
				return Run->OnPaint(
					Args, TextArgs, Geometry, CullingRect, DrawElements, LayerId, WidgetStyle, bParentEnabled
				);
			}

			// Use one edge across all runs on the active row, including inline ruby widgets.
			const FVector2D LocalSize = Geometry.GetLocalSize();
			const float ClipWidth = FMath::Max(0.0f, Row->Left + RevealedWidth);
			DrawElements.PushClip(FSlateClippingZone(Geometry.ToPaintGeometry(
					FVector2D(ClipWidth, LocalSize.Y), FSlateLayoutTransform())
			));
			const int32 PaintedLayer = Run->OnPaint(
				Args, TextArgs, Geometry, CullingRect, DrawElements, LayerId, WidgetStyle, bParentEnabled
			);
			DrawElements.PopClip();
			return PaintedLayer;
		}
	};

	/**
	 * Bridges Slate's wrapped layout and the distance-based reveal state used by the renderer.
	 */
	class FToroRichTextLayout final : public FSlateTextLayout
	{
	public:

		FToroRichTextLayout(SWidget* InOwner, const FTextBlockStyle& InStyle, const FSimpleDelegate& InOnFontsLoaded,
			const TSharedRef<FToroRichTextRevealState>& InState)
			: FSlateTextLayout(InOwner, InStyle)
			, OnFontsLoaded(InOnFontsLoaded)
			, State(InState)
		{}

	private:

		FSimpleDelegate OnFontsLoaded;
		TSharedRef<FToroRichTextRevealState> State;

		void AttachRenderers()
		{
			TArray<FTextRunRenderer> Renderers;
			const TSharedRef<FToroRichTextRenderer> Renderer = MakeShared<FToroRichTextRenderer>(State);
			const TArray<FLineModel>& Lines = GetLineModels();
			for (int32 Idx = 0; Idx < Lines.Num(); Idx++)
			{
				const FString& ModelText = *Lines[Idx].Text;
				if (!ModelText.IsEmpty())
				{
					Renderers.Emplace(Idx, FTextRange(0, ModelText.Len()), Renderer);
				}
			}

			SetRunRenderers(Renderers);
		}

		void UpdateRevealRows() const
		{
			State->Rows.Reset();
			State->TotalDist = 0.0;
			const float InverseScale = 1.0 / GetScale();
			for (const FLineView& Line : GetLineViews())
			{
				if (Line.Blocks.IsEmpty())
				{
					continue;
				}

				float Left = Line.Blocks[0]->GetLocation().X;
				float Right = Left;
				for (const TSharedRef<ILayoutBlock>& Block : Line.Blocks)
				{
					const float X = Block->GetLocation().X;
					Left = FMath::Min(Left, X);
					Right = FMath::Max(Right, X + Block->GetBlockSize().X);
				}

				const float Width = (Right - Left) * InverseScale;
				State->Rows.Add(FIntPoint(Line.ModelIndex, Line.Range.BeginIndex), {
					Left * InverseScale, Width, State->TotalDist
				});

				State->TotalDist += Width;
			}

			// Resolve text offsets only after wrapping, when the visual row and glyph positions are known.
			State->Pauses.Reset(State->ModelPauses.Num());
			for (const FToroRichTextRevealState::FModelPause& Pause : State->ModelPauses)
			{
				State->Pauses.Add({Pause.Seconds, GetPauseDistance(Pause)});
			}

			State->Pauses.Sort([](const auto& A, const auto& B)
			{
				return A.Distance < B.Distance;
			});

			State->bLayoutReady = true;
		}

		float GetPauseDistance(const FToroRichTextRevealState::FModelPause& Pause) const
		{
			float PrevRowEnd = 0.0;
			for (const FLineView& Line : GetLineViews())
			{
				if (Line.ModelIndex > Pause.LineIdx)
				{
					break;
				}

				const FToroRichTextRevealState::FRow* Row = State->Rows.Find(
					FIntPoint(Line.ModelIndex, Line.Range.BeginIndex)
				);
				if (!Row)
				{
					continue;
				}

				PrevRowEnd = Row->StartDistance + Row->Width;
				if (Line.ModelIndex != Pause.LineIdx || Pause.Offset > Line.Range.EndIndex)
				{
					continue;
				}

				if (Pause.Offset <= Line.Range.BeginIndex)
				{
					return Row->StartDistance;
				}

				if (Pause.Offset == Line.Range.EndIndex)
				{
					return PrevRowEnd;
				}

				for (const TSharedRef<ILayoutBlock>& Block : Line.Blocks)
				{
					const FTextRange Range = Block->GetTextRange();
					if (Range.InclusiveContains(Pause.Offset))
					{
						float X = Block->GetLocation().X;
						if (Pause.Offset == Range.BeginIndex || Pause.Offset == Range.EndIndex)
						{
							// Inline widget runs report their origin even at the end of the run.
							const bool bRightToLeft = Block->GetTextContext().TextDirection
								== TextBiDi::ETextDirection::RightToLeft;

							if ((Pause.Offset == Range.EndIndex) != bRightToLeft)
							{
								X += Block->GetBlockSize().X;
							}
						}
						else
						{
							X = Block->GetRun()->GetLocationAt(Block, Pause.Offset - Range.BeginIndex, GetScale()).X;
						}

						return Row->StartDistance + FMath::Clamp(X / GetScale() - Row->Left, 0.0, Row->Width);
					}
				}

				return PrevRowEnd;
			}

			return PrevRowEnd;
		}

		virtual void UpdateLayout() override
		{
			if (State->bPrinting)
			{
				// Install the renderer after Slate's highlight update and before it builds the paint blocks.
				AttachRenderers();
			}
			FSlateTextLayout::UpdateLayout();
			if (State->bPrinting)
			{
				UpdateRevealRows();
			}
		}

		virtual void HandleAllFontFacesFinishLoading() override
		{
			OnFontsLoaded.ExecuteIfBound();
		}
	};
}

ROB_DEFINE_VAR(
	UCommonRichTextBlock,
	bAutoCollapseWithEmptyText,
	bool
);

ROB_DEFINE_VAR(
	UCommonRichTextBlock,
	ScrollStyle,
	TSubclassOf<UCommonTextScrollStyle>
);

ROB_DEFINE_VAR(
	UCommonRichTextBlock,
	MyTextScroller,
	TSharedPtr<STextScroller>
);

ROB_DEFINE_VAR(
	UCommonRichTextBlock,
	ScrollOrientation,
	TEnumAsByte<EOrientation>
);

UToroRichTextBlock::UToroRichTextBlock()
{
	AutoWrapText = true;
	bOverrideDefaultStyle = true;
	DecoratorClasses.Add(UToroRichTextDecorator::StaticClass());
	this->*RobAccess(UCommonRichTextBlock, bAutoCollapseWithEmptyText) = true;
}

void UToroRichTextBlock::PrintText(const FText& InText)
{
	if (InText.IsEmptyOrWhitespace() || !FMath::IsFinite(RevealSpeed) || RevealSpeed <= 0.0f)
	{
		SetText(InText);
		return;
	}

	StopPrinter();
	if (!RevealState)
	{
		RevealState = MakeShared<FToroRichTextRevealState>();
	}
	RevealState->bPrinting = true;
	RevealState->bLayoutReady = false;
	RevealState->VisibleDist = 0.0;
	RevealState->PauseRemaining = 0.0;
	RevealState->NextPauseIdx = 0;

	Super::SetText(InText);
	if (MyRichTextBlock)
	{
		MyRichTextBlock->Refresh();
	}

	StartPrinter();
}

void UToroRichTextBlock::SkipPrinting()
{
	if (!RevealState || !RevealState->bPrinting)
	{
		return;
	}

	StopPrinter();
	RevealState->bPrinting = false;
	if (MyRichTextBlock)
	{
		MyRichTextBlock->Refresh();
	}
}

bool UToroRichTextBlock::IsPrinting() const
{
	return RevealState.IsValid() && RevealState->bPrinting;
}

void UToroRichTextBlock::SetText(const FText& InText)
{
	SkipPrinting();
	Super::SetText(InText);
}

void UToroRichTextBlock::StopPrinter()
{
	if (PrintTimer.IsValid() && MyRichTextBlock.IsValid())
	{
		MyRichTextBlock->UnRegisterActiveTimer(PrintTimer.Pin().ToSharedRef());
	}
	PrintTimer.Reset();
}

void UToroRichTextBlock::StartPrinter()
{
	if (RevealState.IsValid() && RevealState->bPrinting && !PrintTimer.IsValid() && MyRichTextBlock.IsValid())
	{
		PrintTimer = MyRichTextBlock->RegisterActiveTimer(0.0f,
			FWidgetActiveTimerDelegate::CreateUObject(this, &UToroRichTextBlock::OnPrint)
		);
	}
}

EActiveTimerReturnType UToroRichTextBlock::OnPrint(double, float DeltaTime)
{
	if (!RevealState->bLayoutReady)
	{
		return EActiveTimerReturnType::Continue;
	}

	if (!FMath::IsFinite(RevealSpeed) || RevealSpeed <= 0.0f)
	{
		PrintTimer.Reset();
		SkipPrinting();
		return EActiveTimerReturnType::Stop;
	}

	FToroRichTextRevealState& State = *RevealState;
	const float PrevDist = State.VisibleDist;

	// Use the same frame time budget for motion and waits so pauses can end partway through a tick.
	float TimeLeft = DeltaTime;
	while (TimeLeft > 0.0f)
	{
		if (State.PauseRemaining > 0.0f)
		{
			const double Waiting = FMath::Min(TimeLeft, State.PauseRemaining);
			State.PauseRemaining -= Waiting;
			TimeLeft -= Waiting;
			continue;
		}

		if (!State.Pauses.IsValidIndex(State.NextPauseIdx))
		{
			State.VisibleDist += TimeLeft * RevealSpeed;
			break;
		}

		const FToroRichTextRevealState::FPause& Pause = State.Pauses[State.NextPauseIdx];
		const float DistToPause = FMath::Max(0.0, Pause.Distance - State.VisibleDist);
		const float TimeToPause = DistToPause / RevealSpeed;
		if (TimeLeft < TimeToPause)
		{
			State.VisibleDist += TimeLeft * RevealSpeed;
			break;
		}

		TimeLeft -= TimeToPause;
		State.VisibleDist += DistToPause;
		State.PauseRemaining = Pause.Seconds;
		State.NextPauseIdx++;
	}

	if (State.PauseRemaining <= 0.0
		&& State.VisibleDist >= State.TotalDist
		&& !State.Pauses.IsValidIndex(State.NextPauseIdx))
	{
		PrintTimer.Reset();
		SkipPrinting();
		return EActiveTimerReturnType::Stop;
	}

	if (State.VisibleDist != PrevDist)
	{
		MyRichTextBlock->Invalidate(EInvalidateWidgetReason::Paint);
	}

	return EActiveTimerReturnType::Continue;
}

TSharedRef<SWidget> UToroRichTextBlock::RebuildWidget()
{
	StopPrinter();
	if (!RevealState)
	{
		RevealState = MakeShared<FToroRichTextRevealState>();
	}
	RevealState->bLayoutReady = false;

	// Create RichText slate widget
	{
		UpdateStyleData();

		TArray<TSharedRef<ITextDecorator>> Decorators;
		CreateDecorators(Decorators);

		const FSimpleDelegate OnFontsLoaded = OnAllFontFacesFinishLoading.IsBound()
			? BIND_UOBJECT_DELEGATE(FSimpleDelegate, SlateHandleAllFontFacesFinishLoading)
			: FSimpleDelegate();

		PRAGMA_DISABLE_DEPRECATION_WARNINGS
		MyRichTextBlock = SNew(SRichTextBlock)
			.TextStyle(bOverrideDefaultStyle ? &DefaultTextStyleOverride : &DefaultTextStyle)
			.Marshaller(MakeShared<FToroRichTextMarshaller>(
				CreateMarkupParser(),
				CreateMarkupWriter(),
				MoveTemp(Decorators),
				StyleInstance.Get(),
				RevealState.ToSharedRef()
			))
			.CreateSlateTextLayout(FCreateSlateTextLayout::CreateLambda(
				[OnFontsLoaded, State = RevealState.ToSharedRef()](SWidget* Owner, const FTextBlockStyle& Style)
					-> TSharedRef<FSlateTextLayout>
				{
					return MakeShared<FToroRichTextLayout>(Owner, Style, OnFontsLoaded, State);
				}
			));
		PRAGMA_ENABLE_DEPRECATION_WARNINGS
	}

	const UCommonTextScrollStyle* Scroll = (this->*RobAccess(UCommonRichTextBlock, ScrollStyle)).GetDefaultObject();
	if (!Scroll)
	{
		StartPrinter();
		return MyRichTextBlock.ToSharedRef();
	}

	// Create ScrollBox slate widget
	{
		if (GetClipping() == EWidgetClipping::Inherit)
		{
			SetClipping(EWidgetClipping::OnDemand);
		}

		this->*RobAccess(UCommonRichTextBlock, MyTextScroller) =
			SNew(STextScroller)
			.ScrollOptions(Scroll->ToScrollOptions())
			.ScrollOrientation(this->*RobAccess(UCommonRichTextBlock, ScrollOrientation))
			[
				MyRichTextBlock.ToSharedRef()
			];

		MyRichTextBlock->SetVisibility(EVisibility::SelfHitTestInvisible);

#if WIDGET_INCLUDE_RELFECTION_METADATA
		MyRichTextBlock->AddMetadata<FReflectionMetaData>(
			MakeShared<FReflectionMetaData>(GetFName(), GetClass(), this, GetSourceAssetOrClass())
		);
#endif

		StartPrinter();
		return (this->*RobAccess(UCommonRichTextBlock, MyTextScroller)).ToSharedRef();
	}
}

void UToroRichTextBlock::ReleaseSlateResources(bool bReleaseChildren)
{
	StopPrinter();
	Super::ReleaseSlateResources(bReleaseChildren);
}

#if WITH_EDITOR
void UToroRichTextBlock::OnCreationFromPalette()
{
	// Super just sets it to a different style
	// Super::OnCreationFromPalette();
	SetStyle(UToroTextStyleHud::StaticClass());
}
#endif
