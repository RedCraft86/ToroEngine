// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserInterface/Widgets/ToroGameMenuWidget.h"
#include "GeneralProjectSettings.h"
#include "Components/TextBlock.h"
#include "CommonButtonBase.h"

void UToroGameMenuWidget::HandleSettings() const
{
	// TODO: Push settings menu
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
}
