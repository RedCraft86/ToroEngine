// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "GameFramework/HUD.h"
#include "ToroPlayerHUD.generated.h"

/**
 * Base player HUD for the ToroEngine framework.
 */
UCLASS(MinimalAPI, Blueprintable, BlueprintType, meta = (ChildCanTick = true))
class AToroPlayerHUD : public AHUD
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API AToroPlayerHUD();

	/**
	 * Returns the Toro player HUD, or nullptr if no matching HUD is available.
	 * @param Class Optional subclass filter. Leave unset to accept any Toro player HUD.
	 */
	UFUNCTION(BlueprintPure, Category = ToroEngine,
		meta = (WorldContext = ContextObject, DeterminesOutputType = Class))
	[[nodiscard]] static TOROSYSTEMS_API AToroPlayerHUD* GetPlayerHUD(
		const UObject* ContextObject, TSubclassOf<AToroPlayerHUD> Class);

	/** Returns the player HUD as T, or nullptr if no compatible HUD is available. */
	template<typename T = AToroPlayerHUD>
	[[nodiscard]] static T* Get(const UObject* Context)
	{
		static_assert(TIsDerivedFrom<T, AToroPlayerHUD>::Value,
			"T must derive from AToroPlayerHUD");
		return Cast<T>(GetPlayerHUD(Context, T::StaticClass()));
	}
};
