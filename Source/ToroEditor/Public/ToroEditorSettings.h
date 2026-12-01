// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Engine/DeveloperSettings.h"
#include "ToroEditorSettings.generated.h"

/**
 * Main developer settings for ToroEngine's editor module.
 */
UCLASS(MinimalAPI, Config = Editor, DefaultConfig,
	NotBlueprintable, NotBlueprintType, DisplayName = "ToroEngine (Editor)")
class UToroEditorSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:

	TOROEDITOR_API UToroEditorSettings();

	/** Returns the read-only class defaults for a ToroEditorSettings. */
	static const UToroEditorSettings* Get()
	{
		return GetDefault<UToroEditorSettings>();
	}
};
