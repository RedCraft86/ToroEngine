// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserSettings/ToroGameUserSettings.h"

UToroGameUserSettings::UToroGameUserSettings()
{
}

UToroGameUserSettings* UToroGameUserSettings::GetGameUserSettingsByClass(
	TSubclassOf<UToroGameUserSettings> Class)
{
	UToroGameUserSettings* FoundObj = Cast<UToroGameUserSettings>(GetGameUserSettings());
	if (!IsValid(FoundObj) || (IsValid(Class) && !FoundObj->IsA(Class)))
	{
		return nullptr;
	}

	return FoundObj;
}
