// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Cutscene/ToroCutsceneWidget.h"
#include "Cutscene/CutsceneSubsystem.h"
#include "UserInterface/ToroPlayerHUD.h"
#include "UserInterface/UserInterfaceConfig.h"
#include "UserInterface/Elements/ToroRichTextBlock.h"
#include "UserInterface/Widgets/ToroDialogWidget.h"
#include "CommonButtonBase.h"
#include "Engine/World.h"

UToroCutsceneWidget::UToroCutsceneWidget()
{
}

UToroCutsceneWidget* UToroCutsceneWidget::Push(const UObject* ContextObject)
{
	AToroPlayerHUD* HUD = AToroPlayerHUD::Get(ContextObject);
	if (!IsValid(HUD))
	{
		return nullptr;
	}

	const TSubclassOf<UUserWidget> WidgetClass = UUserInterfaceConfig::Get().MenuWidgets.Get(StaticClass());
	return Cast<UToroCutsceneWidget>(HUD->AddWidget(WidgetClass.Get(), EToroWidgetLayer::Menu));
}

void UToroCutsceneWidget::RequestSkipCutscene()
{
	if (!bSkipping && CutsceneSystem.IsValid() && CutsceneSystem->IsSkippable())
	{
		bSkipping = true;
		if (auto* Dialog = UToroDialogWidget::Create(this,
			INVTEXT("Are you sure?"),
			INVTEXT("Skipping cutscenes may prevent understanding some gameplay or story events."),
			TArray{INVTEXT("Skip"), INVTEXT("Cancel")},
			true
		))
		{
			Dialog->BindUObject(this, &UToroCutsceneWidget::SkipCutscene);
		}
		else
		{
			bSkipping = false;
		}
	}
}

void UToroCutsceneWidget::SkipCutscene(int32 Value)
{
	bSkipping = Value == 0;
	if (bSkipping && CutsceneSystem.IsValid())
	{
		CutsceneSystem->SkipCutscene();
		SkipButton->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UToroCutsceneWidget::OnSubtitlesChanged(const FText& Text) const
{
	SubtitleText->SetText(Text);
	SubtitleWrapper->SetVisibility(Text.IsEmptyOrWhitespace()
		? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible
	);
}

void UToroCutsceneWidget::NativeConstruct()
{
	Super::NativeConstruct();
	SkipButton->OnClicked().RemoveAll(this);
	SkipButton->OnClicked().AddUObject(this, &UToroCutsceneWidget::RequestSkipCutscene);
}

void UToroCutsceneWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	if ((TickInterval -= InDeltaTime) <= 0.0f)
	{
		TickInterval = 0.1f;
		SkipButton->SetVisibility(
		   !bSkipping && CutsceneSystem.IsValid() && CutsceneSystem->IsSkippable()
		   ? ESlateVisibility::Visible : ESlateVisibility::Collapsed
	   );
	}
}

bool UToroCutsceneWidget::NativeOnHandleBackAction()
{
	RequestSkipCutscene();
	return true;
}

void UToroCutsceneWidget::NativeOnDeactivated()
{
	bSkipping = false;
	TickInterval = 0.0f;
	if (CutsceneSystem.IsValid())
	{
		CutsceneSystem->OnSubtitlesChanged().RemoveAll(this);
		CutsceneSystem.Reset();
	}
	OnSubtitlesChanged(FText::GetEmpty());
	Super::NativeOnDeactivated();
}

void UToroCutsceneWidget::NativeOnActivated()
{
	Super::NativeOnActivated();
	const UWorld* World = GetWorld();
	CutsceneSystem = IsValid(World) ? World->GetSubsystem<UCutsceneSubsystem>() : nullptr;

	OnSubtitlesChanged(FText::GetEmpty());
	if (CutsceneSystem.IsValid())
	{
		CutsceneSystem->OnSubtitlesChanged().RemoveAll(this);
		CutsceneSystem->OnSubtitlesChanged().AddUObject(this, &UToroCutsceneWidget::OnSubtitlesChanged);
	}
}
