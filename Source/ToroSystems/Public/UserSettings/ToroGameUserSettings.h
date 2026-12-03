// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "GameFramework/GameUserSettings.h"
#include "ToroGameUserSettings.generated.h"

/**
 * Base game user settings for the ToroEngine framework.
 */
UCLASS(MinimalAPI, Config = GameUserSettings, ConfigDoNotCheckDefaults, Blueprintable, BlueprintType)
class UToroGameUserSettings : public UGameUserSettings
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UToroGameUserSettings();

	/**
	 * Returns the active Toro game user settings, or nullptr if no matching instance is available.
	 * @param Class Optional subclass filter. Leave unset to accept any Toro game user settings.
	 */
	UFUNCTION(BlueprintPure, Category = ToroEngine,
		meta = (DisplayName = "Get Game User Settings", DeterminesOutputType = Class))
	[[nodiscard]] static TOROSYSTEMS_API UToroGameUserSettings* GetGameUserSettingsByClass(
		TSubclassOf<UToroGameUserSettings> Class);

	/** Returns the active game user settings as T, or nullptr if no compatible instance is available. */
	template <typename T = UToroGameUserSettings>
	[[nodiscard]] static T* Get()
	{
		static_assert(TIsDerivedFrom<T, UToroGameUserSettings>::Value,
			"T must derive from UToroGameUserSettings");
		return Cast<T>(GetGameUserSettingsByClass(T::StaticClass()));
	}
};
