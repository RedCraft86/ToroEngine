// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Utilities/ToroRuntimeSettings.h"

UToroRuntimeSettings::UToroRuntimeSettings()
{
	CategoryName = TEXT("Project");
	SectionName = TEXT("ToroEngineRuntime");
}

const UToroRuntimeSettings* UToroRuntimeSettings::GetToroEngineSettings(TSubclassOf<UToroRuntimeSettings> Class)
{
	return (IsValid(Class) && !Class->HasAnyClassFlags(CLASS_Abstract))
		? Class->GetDefaultObject<UToroRuntimeSettings>()
		: nullptr;
}
