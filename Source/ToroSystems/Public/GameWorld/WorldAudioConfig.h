// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UObject/SoftObjectPtr.h"
#include "Utilities/ToroRuntimeSettings.h"
#include "WorldAudioConfig.generated.h"

class USoundControlBus;

/** Selects which world audio bus receives a gameplay dip. */
UENUM(BlueprintInternalUseOnly)
enum class EWorldAudioType : uint8
{
	Diegetic,
	NonDiegetic,
};

/**
 * Configures the buses used by world audio dip requests.
 * Each bus must have a stage in the user settings audio mix.
 */
UCLASS(Config = Game, DefaultConfig, NotBlueprintable, BlueprintType)
class TOROSYSTEMS_API UWorldAudioConfig final : public UToroRuntimeSettings
{
	GENERATED_BODY()

public:

	TORO_RUNTIME_SETTINGS_GETTER(UWorldAudioConfig);

	UWorldAudioConfig();

	/** Dip bus for sounds that originate in the game world. */
	UPROPERTY(Config, EditAnywhere, Category = Settings)
	TSoftObjectPtr<USoundControlBus> Diegetic;

	/** Dip bus for sounds outside the game world, such as score or UI audio routed to this bus. */
	UPROPERTY(Config, EditAnywhere, Category = Settings)
	TSoftObjectPtr<USoundControlBus> NonDiegetic;
};
