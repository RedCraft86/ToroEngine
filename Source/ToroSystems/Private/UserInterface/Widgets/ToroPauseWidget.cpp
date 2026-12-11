// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserInterface/Widgets/ToroPauseWidget.h"
#include "UserInterface/Widgets/ToroDialogWidget.h"
#include "GameWorld/ToroWorldSettings.h"
#include "Libraries/ToroWorldLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "CommonButtonBase.h"
#include "UserInterface/ToroPlayerHUD.h"
#include "UserInterface/UserInterfaceConfig.h"

UToroPauseWidget::UToroPauseWidget()
{
	bPausesGame = true;
}

bool UToroPauseWidget::Push(const UObject* ContextObject)
{
	AToroPlayerHUD* HUD = AToroPlayerHUD::Get(ContextObject);
	return IsValid(HUD->AddWidget(UUserInterfaceConfig::Get().GetMenuClass(StaticClass()), EToroWidgetLayer::Menu));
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

UE5Coro::TCoroutine<> UToroPauseWidget::TransitionToLevel(const TSoftObjectPtr<UWorld>& Map) const
{
	static constexpr float FadeTime = 1.0f;

	if (APlayerCameraManager* PCM = GetOwningPlayerCameraManager())
	{
		PCM->StartCameraFade(0.0f, 1.0f, FadeTime, FLinearColor::Black, false, true);
		co_await UE5Coro::Latent::UnpausedSeconds(FadeTime);
	}

	if (Map.IsNull())
	{
		UToroWorldLibrary::ReloadLevel(this);
	}
	else
	{
		UGameplayStatics::OpenLevelBySoftObjectPtr(this, Map);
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

bool UToroPauseWidget::NativeOnHandleBackAction()
{
	if (!bIsBackHandler || !IsActivated())
	{
		return false;
	}

	DeactivateWidget();
	return true;
}
