// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "ToroEditorSettings.h"
#include "Configs/ToroConfigSettingsMerge.h"

UToroEditorSettings::UToroEditorSettings()
{
	CategoryName = TEXT("Project");
	SectionName = TEXT("ToroEngineEditor");

	(*ApplyDefaultConfigsButton).AddStatic(&FToroConfigSettingsMerge::MergeAllConfigs, true);
}
