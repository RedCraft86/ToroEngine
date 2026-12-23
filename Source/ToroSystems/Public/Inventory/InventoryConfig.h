// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "DataTypes/ToroWidgetOverrides.h"
#include "Utilities/ToroRuntimeSettings.h"
#include "InventoryConfig.generated.h"

/**
 * Project settings for how inventory fragments appear in item details.
 * Equipment and readable fragments have widget overrides by default.
 */
UCLASS(Config = Game, DefaultConfig, NotBlueprintable, BlueprintType)
class TOROSYSTEMS_API UInventoryConfig : public UToroRuntimeSettings
{
	GENERATED_BODY()

public:

	UInventoryConfig();

	/** Returns the active project inventory settings. */
	TORO_RUNTIME_SETTINGS_GETTER(UInventoryConfig);

	/** Maps each fragment's native detail widget class to the widget class shown in item details. */
	UPROPERTY(Config, EditAnywhere, Category = Widgets)
	FToroWidgetOverrides FragmentWidgets;
};
