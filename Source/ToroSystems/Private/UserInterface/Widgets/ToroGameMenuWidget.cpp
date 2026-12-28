// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserInterface/Widgets/ToroGameMenuWidget.h"
#include "UserSettings/Widgets/ToroSettingsWidget.h"
#include "Tutorials/ToroTutorialWidget.h"
#include "Libraries/ToroWorldLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "GeneralProjectSettings.h"
#include "Components/TextBlock.h"
#include "CommonButtonBase.h"

void UToroGameMenuWidget::HandleSettings() const
{
	UToroSettingsWidget::Push(this);
}

void UToroGameMenuWidget::HandleTutorials() const
{
	UToroTutorialWidget::Push(this);
}

UE5Coro::TCoroutine<> UToroGameMenuWidget::TransitionToLevel(TSoftObjectPtr<UWorld> Map) const
{
	static constexpr float FadeTime = 1.0f;

	if (APlayerCameraManager* PCM = GetOwningPlayerCameraManager())
	{
		PCM->StartCameraFade(0.0f, 1.0f, FadeTime, FLinearColor::Black, true, true);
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

void UToroGameMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	FString VersionStr = TEXT("[Unknown Version]");
	if (const UGeneralProjectSettings* ProjectSettings = GetDefault<UGeneralProjectSettings>())
	{
		VersionStr = FString::Printf(TEXT("Version: %s-%s"),
			*ProjectSettings->ProjectVersion, *FString(LexToString(FApp::GetBuildConfiguration())).ToUpper());

		if (!ProjectSettings->ProjectDebugTitleInfo.IsEmptyOrWhitespace())
		{
			VersionStr.Appendf(TEXT(" | %s"), *ProjectSettings->ProjectDebugTitleInfo.ToString());
		}
	}
	VersionText->SetText(FText::FromString(VersionStr));

	SettingsButton->OnClicked().RemoveAll(this);
	SettingsButton->OnClicked().AddUObject(this, &UToroGameMenuWidget::HandleSettings);

	TutorialsButton->OnClicked().RemoveAll(this);
	TutorialsButton->OnClicked().AddUObject(this, &UToroGameMenuWidget::HandleTutorials);
}
