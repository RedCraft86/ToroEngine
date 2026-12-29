// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UObject/SoftObjectPtr.h"
#include "GameWorld/ToroWorldConfig.h"
#include "GameFlowConfig.generated.h"

class UGameFlowGraph;

/**
 * Configures the game flow state machine for a map through its Toro world settings.
 */
USTRUCT(BlueprintType)
struct TOROSYSTEMS_API FGameFlowConfig final : public FToroWorldConfig
{
	GENERATED_BODY();

	FGameFlowConfig();

	/** Delay in seconds after world BeginPlay before starting the graph. Defaults to 5 and has a minimum of 1. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = GameFlow,
		meta = (ClampMin = 1.0f, UIMin = 1.0f, Units = "s"))
	float FlowStartDelay;

	/** Graph class to run for this map. If unset or unavailable, game flow does not start. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = GameFlow, NoClear, meta = (AllowAbstract = false))
	TSoftClassPtr<UGameFlowGraph> LevelGraph;

	/** Returns the config borrowed from the context's world settings, or nullptr if unavailable. */
	[[nodiscard]] static const FGameFlowConfig* Get(const UObject* Context);
};
