// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UObject/Object.h"
#include "UserSettingsBuilder.generated.h"

class UUserSettingsManager;
class FUserSettingsRegistry;

/**
 * Populates the pages and settings used by the user settings interface.
 * Select a native builder class in the project settings to customize the registry.
 */
UCLASS(MinimalAPI, NotBlueprintable, BlueprintType)
class UUserSettingsBuilder : public UObject
{
	GENERATED_BODY()

public:

	/**
	 * Builds the registry using the configured builder and settings manager.
	 * Clears the registry if the manager or builder is unavailable.
	 * @param Settings Manager to bind to. If omitted, uses the active Toro settings manager.
	 */
	static void Build(FUserSettingsRegistry& Registry, UUserSettingsManager* Settings = nullptr);

protected:

	/**
	 * Replaces the registry contents with Toro's default pages and binds them to Settings.
	 * Override to provide custom pages. Call the base implementation first to keep the defaults.
	 */
	virtual void BuildRegistry(FUserSettingsRegistry& Registry, UUserSettingsManager& Settings) const;
};
