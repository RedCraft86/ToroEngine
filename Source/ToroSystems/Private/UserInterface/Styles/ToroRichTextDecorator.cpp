// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserInterface/Styles/ToroRichTextDecorator.h"
#include "UserInterface/UserInterfaceConfig.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/SBoxPanel.h"
#include "Math/UnrealMathUtility.h"
#include "Misc/CString.h"

namespace
{
	class FToroRichTextDecorator final : public FRichTextDecorator
	{
	public:

		FToroRichTextDecorator(URichTextBlock* InOwner)
			: FRichTextDecorator(InOwner)
		{}

	private:

		static void ApplyInlineInfo(const FTextRunInfo& RunInfo, FTextBlockStyle& TextStyle)
		{
			const UUserInterfaceConfig& Config = UUserInterfaceConfig::Get();

			FSlateFontInfo& FontInfo = TextStyle.Font;
			if (const FString* FontStr = RunInfo.MetaData.Find(TEXT("font")))
			{
				Config.ResolveFont(FontInfo, *FontStr);
			}

			if (const FString* FaceStr = RunInfo.MetaData.Find(TEXT("face")))
			{
				FontInfo.TypefaceFontName = **FaceStr;
			}

			const FString* SizeStr = RunInfo.MetaData.Find(TEXT("size"));
			if (SizeStr && SizeStr->IsNumeric())
			{
				const float Size = FCString::Atof(**SizeStr);
				if (FMath::IsFinite(Size) && Size >= 1.0f)
				{
					FontInfo.Size = Size;
				}
			}

			if (const FString* ColorStr = RunInfo.MetaData.Find(TEXT("color")))
			{
				FLinearColor FontColor;
				if (Config.ResolveColor(FontColor, *ColorStr))
				{
					TextStyle.ColorAndOpacity = FSlateColor(FontColor);
				}
			}
		}

		virtual bool Supports(const FTextRunParseResults& RunInfo, const FString& Text) const override
		{
			return RunInfo.Name == TEXT("span");
		}

		virtual void CreateDecoratorText(const FTextRunInfo& RunInfo,
			FTextBlockStyle& TextStyle, FString& InOutString) const override
		{
			ApplyInlineInfo(RunInfo, TextStyle);
			InOutString += RunInfo.Content.ToString();
		}

		virtual TSharedPtr<SWidget> CreateDecoratorWidget(const FTextRunInfo& RunInfo,
			const FTextBlockStyle& DefaultTextStyle) const override
		{
			const FString* RubyStr = RunInfo.MetaData.Find(TEXT("ruby"));
			const FString RubyText = RubyStr ? RubyStr->TrimStartAndEnd() : FString();
			if (RubyText.IsEmpty())
			{
				return FRichTextDecorator::CreateDecoratorWidget(RunInfo, DefaultTextStyle);
			}

			FTextBlockStyle TextStyle = DefaultTextStyle;
			ApplyInlineInfo(RunInfo, TextStyle);

			float RubyScale = 0.5f;
			const FString* RubyScaleStr = RunInfo.MetaData.Find(TEXT("rubyscale"));
			if (RubyScaleStr && RubyScaleStr->IsNumeric())
			{
				const float Size = FCString::Atof(**RubyScaleStr);
				if (FMath::IsFinite(Size) && Size > 0.1f)
				{
					RubyScale = Size;
				}
			}

			FSlateFontInfo RubyFont = TextStyle.Font;
			RubyFont.Size *= FMath::Max(RubyScale, 0.1f);

			return SNew(SVerticalBox)
				+SVerticalBox::Slot()
				.HAlign(HAlign_Center)
				.AutoHeight()
				[
					SNew(STextBlock)
					.TextStyle(&TextStyle)
					.Font(RubyFont)
					.Text(FText::FromString(*RubyText))
				]
				+SVerticalBox::Slot()
				.HAlign(HAlign_Center)
				.AutoHeight()
				[
					SNew(STextBlock)
					.TextStyle(&TextStyle)
					.Text(RunInfo.Content)
				];
		}
	};
}

TSharedPtr<ITextDecorator> UToroRichTextDecorator::CreateDecorator(URichTextBlock* InOwner)
{
	return MakeShared<FToroRichTextDecorator>(InOwner);
}
