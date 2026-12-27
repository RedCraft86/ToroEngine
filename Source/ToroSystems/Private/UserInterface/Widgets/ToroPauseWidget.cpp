// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserInterface/Widgets/ToroPauseWidget.h"
#include "UserInterface/Widgets/ToroDialogWidget.h"
#include "UserInterface/UserInterfaceConfig.h"
#include "UserInterface/ToroPlayerHUD.h"
#include "GameWorld/ToroWorldSettings.h"
#include "Utilities/ToroLogging.h"
#include "CommonButtonBase.h"

UToroPauseWidget::UToroPauseWidget()
{
	bPausesGame = true;
}

UToroPauseWidget* UToroPauseWidget::Push(const UObject* ContextObject)
{
	AToroPlayerHUD* HUD = AToroPlayerHUD::Get(ContextObject);
	if (!IsValid(HUD))
	{
		return nullptr;
	}

	const TSubclassOf<UUserWidget> WidgetClass = UUserInterfaceConfig::Get().MenuWidgets.Get(StaticClass());
	return Cast<UToroPauseWidget>(HUD->AddWidget(WidgetClass.Get(), EToroWidgetLayer::Menu));
}

void UToroPauseWidget::HandleResume()
{
	NativeOnHandleBackAction();
}

void UToroPauseWidget::HandleReload()
{
	if (AToroWorldSettings::IsWorldType(this, WorldTypeTags::Gameplay))
	{
		UToroDialogWidget::Create(this,
			INVTEXT("Are you sure?"),
			INVTEXT("Proceeding will cause loss of unsaved progress."),
			TArray{INVTEXT("Proceed"), INVTEXT("Cancel")},
			true
		)->BindUObject(this, &UToroPauseWidget::AcceptLevelChange, TSoftObjectPtr<UWorld>{});
	}
	else
	{
		AcceptLevelChange(0, {});
	}
}

void UToroPauseWidget::HandleMainMenu()
{
	if (MainMenuLevel.IsNull())
	{
		TORO_LOG(Warning, TEXT("Cannot return to the main menu because MainMenuLevel is unset."));
		return;
	}

	if (AToroWorldSettings::IsWorldType(this, WorldTypeTags::Gameplay))
	{
		UToroDialogWidget::Create(this,
			INVTEXT("Are you sure?"),
			INVTEXT("Proceeding will cause loss of unsaved progress."),
			TArray{INVTEXT("Proceed"), INVTEXT("Cancel")},
			true
		)->BindUObject(this, &UToroPauseWidget::AcceptLevelChange, MainMenuLevel);
	}
	else
	{
		AcceptLevelChange(0, MainMenuLevel);
	}
}

void UToroPauseWidget::AcceptLevelChange(int32 Option, TSoftObjectPtr<UWorld> Map)
{
	if (Option == 0)
	{
		TransitionToLevel(Map);
		SetVisibility(ESlateVisibility::HitTestInvisible);
	}
}

void UToroPauseWidget::NativeConstruct()
{
	Super::NativeConstruct();

	ResumeButton->OnClicked().RemoveAll(this);
	ResumeButton->OnClicked().AddUObject(this, &UToroPauseWidget::HandleResume);

	ReloadButton->OnClicked().RemoveAll(this);
	ReloadButton->OnClicked().AddUObject(this, &UToroPauseWidget::HandleReload);

	MainMenuButton->OnClicked().RemoveAll(this);
	MainMenuButton->OnClicked().AddUObject(this, &UToroPauseWidget::HandleMainMenu);
}
