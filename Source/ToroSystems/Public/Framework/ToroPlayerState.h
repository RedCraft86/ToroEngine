// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "GameFramework/PlayerState.h"
#include "ToroPlayerState.generated.h"

/**
 * Base player state for the ToroEngine framework.
 */
UCLASS(MinimalAPI, Blueprintable, BlueprintType, meta = (ChildCanTick = true))
class AToroPlayerState : public APlayerState
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API AToroPlayerState();

	/**
	 * Returns the Toro player state, or nullptr if no matching state is available.
	 * @param Class Optional subclass filter. Leave unset to accept any Toro player state.
	 */
	UFUNCTION(BlueprintPure, Category = ToroEngine,
		meta = (WorldContext = ContextObject, DeterminesOutputType = Class))
	[[nodiscard]] static TOROSYSTEMS_API AToroPlayerState* GetPlayerState(
		const UObject* ContextObject, TSubclassOf<AToroPlayerState> Class);

	/** Returns the player state as T, or nullptr if no compatible state is available. */
	template<typename T = AToroPlayerState>
	[[nodiscard]] static T* Get(const UObject* Context)
	{
		static_assert(TIsDerivedFrom<T, AToroPlayerState>::Value,
			"T must derive from AToroPlayerState");
		return Cast<T>(GetPlayerState(Context, T::StaticClass()));
	}
};
