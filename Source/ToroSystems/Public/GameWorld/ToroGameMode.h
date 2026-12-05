// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "GameFramework/GameModeBase.h"
#include "ToroGameMode.generated.h"

/**
 * Base game mode that supplies ToroEngine's default game state, player controller,
 * player character, player state, and HUD classes used by the framework.
 */
UCLASS(Blueprintable, BlueprintType, meta = (ChildCanTick = true))
class TOROSYSTEMS_API AToroGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:

	AToroGameMode();

	/**
	 * Returns the context's Toro game mode, or nullptr if no matching mode exists.
	 * @param Class Optional subclass filter. Leave unset to accept any Toro game mode.
	 */
	UFUNCTION(BlueprintPure, Category = ToroEngine,
		meta = (WorldContext = ContextObject, DeterminesOutputType = Class))
	[[nodiscard]] static AToroGameMode* GetGameMode(
		const UObject* ContextObject, TSubclassOf<AToroGameMode> Class);

	/** Returns the context's game mode as T, or nullptr if no compatible mode exists. */
	template<typename T = AToroGameMode>
	[[nodiscard]] static T* Get(const UObject* Context)
	{
		static_assert(TIsDerivedFrom<T, AToroGameMode>::Value,
			"T must derive from AToroGameMode");
		return Cast<T>(GetGameMode(Context, T::StaticClass()));
	}
};
