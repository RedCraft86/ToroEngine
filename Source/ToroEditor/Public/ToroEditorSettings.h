// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Engine/DeveloperSettings.h"
#include "DataTypes/ToroButtonStruct.h"
#include "ToroEditorSettings.generated.h"

/**
 * Main developer settings for ToroEngine's editor module.
 */
UCLASS(Config = Editor, DefaultConfig, NotBlueprintable, NotBlueprintType, DisplayName = "ToroEngine (Editor)")
class TOROEDITOR_API UToroEditorSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:

	UToroEditorSettings();

	/** Returns the read-only class defaults for a ToroEditorSettings. */
	static const UToroEditorSettings* Get()
	{
		return GetDefault<UToroEditorSettings>();
	}

	/**
	 * Applies ToroEngine's config presets under ToroEngine/Config/Presets/ to the project's default configs.
	 * Restart Unreal Editor afterward. Nothing is applied automatically unless clicked, project edits are allowed.
	 */
	UPROPERTY(EditAnywhere, Category = Framework, DisplayName = "Apply Default Configs", meta = (WholeRowButton))
	FToroButtonStruct ApplyDefaultConfigsButton;
};
