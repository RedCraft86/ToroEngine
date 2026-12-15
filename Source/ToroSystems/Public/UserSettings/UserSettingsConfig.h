// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "GameplayTagContainer.h"
#include "UObject/SoftObjectPtr.h"
#include "Utilities/ToroRuntimeSettings.h"
#include "UserSettingsConfig.generated.h"

class USoundControlBus;
class USoundControlBusMix;
class UUserSettingsBuilder;

/**
 * Project defaults for building the user settings UI and connecting volume settings to audio modulation.
 */
UCLASS(Config = Game, DefaultConfig, NotBlueprintable, BlueprintType)
class TOROSYSTEMS_API UUserSettingsConfig : public UToroRuntimeSettings
{
	GENERATED_BODY()

public:

	UUserSettingsConfig();

	/** Returns the read-only project settings. */
	TORO_RUNTIME_SETTINGS_GETTER(UUserSettingsConfig);

	/** Class reference to the user settings UI builder. */
	UPROPERTY(Config, EditAnywhere, Category = Settings, NoClear, meta = (AllowAbstract = false))
	TSoftClassPtr<UUserSettingsBuilder> SettingsBuilder;

	/** Control bus mix activated by the user settings system. */
	UPROPERTY(Config, EditAnywhere, Category = Settings)
	TSoftObjectPtr<USoundControlBusMix> AudioMix;

	/** Maps audio setting tags to the control buses that receive their volume changes. */
	UPROPERTY(Config, EditAnywhere, Category = Settings, meta = (Categories = "UserSetting.Audio", ShowOnlyLeafTag))
	TMap<FGameplayTag, TSoftObjectPtr<USoundControlBus>> AudioChannels;

	/** Synchronously loads the bus for an exact tag match. Returns nullptr if no bus is mapped, or loading fails. */
	[[nodiscard]] USoundControlBus* GetAudioChannel(const FGameplayTag& InChannel) const;
};
