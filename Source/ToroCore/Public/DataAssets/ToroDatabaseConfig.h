// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "ToroDatabase.h"
#include "Utilities/ToroRuntimeSettings.h"
#include "ToroDatabaseConfig.generated.h"

/**
 * Project-wide database registrations and the idle timeout used by each world's cache.
 */
UCLASS(Config = Game, DefaultConfig, NotBlueprintable, BlueprintType)
class TOROCORE_API UToroDatabaseConfig final : public UToroRuntimeSettings
{
	GENERATED_BODY()

public:

	/** Returns the active project database settings. */
	TORO_RUNTIME_SETTINGS_GETTER(UToroDatabaseConfig);

	/** Seconds a matched database stays cached without another lookup. */
	UPROPERTY(Config, EditAnywhere, Category = Databases, meta = (ClampMin = 60.0f, UIMin = 60.0f, Units = "s"))
	float CacheTime = 300.0f;

	/** Soft references to the database assets available for lookup. */
	UPROPERTY(Config, EditAnywhere, Category = Databases)
	TSet<TSoftObjectPtr<UToroDatabase>> Databases;
};
