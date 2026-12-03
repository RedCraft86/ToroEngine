// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "GameFramework/GameStateBase.h"
#include "ToroGameState.generated.h"

/**
 * Base game state for the ToroEngine framework.
 */
UCLASS(MinimalAPI, Blueprintable, BlueprintType, meta = (ChildCanTick = true))
class AToroGameState : public AGameStateBase
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API AToroGameState();

	/**
	 * Returns the context's Toro game state, or nullptr if no matching game state is available.
	 * @param Class Optional subclass filter. Leave unset to accept any Toro game state.
	 */
	UFUNCTION(BlueprintPure, Category = ToroEngine,
		meta = (WorldContext = ContextObject, DeterminesOutputType = Class))
	[[nodiscard]] static TOROSYSTEMS_API AToroGameState* GetGameState(
		const UObject* ContextObject, TSubclassOf<AToroGameState> Class);

	/** Returns the context's game state as T, or nullptr if no compatible game state is available. */
	template<typename T = AToroGameState>
	[[nodiscard]] static T* Get(const UObject* Context)
	{
		static_assert(TIsDerivedFrom<T, AToroGameState>::Value,
			"T must derive from AToroGameState");
		return Cast<T>(GetGameState(Context, T::StaticClass()));
	}
};
