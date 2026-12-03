// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "GameFramework/PlayerController.h"
#include "ToroPlayerController.generated.h"

/**
 * Base player controller for the ToroEngine framework.
 * Uses AToroPlayerCameraManager by default.
 */
UCLASS(MinimalAPI, Blueprintable, BlueprintType)
class AToroPlayerController : public APlayerController
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API AToroPlayerController();

	/**
	 * Returns the Toro player controller, or nullptr if no matching controller is available.
	 * @param Class Optional subclass filter. Leave unset to accept any Toro player controller.
	 */
	UFUNCTION(BlueprintPure, Category = ToroEngine,
		meta = (WorldContext = ContextObject, DeterminesOutputType = Class))
	[[nodiscard]] static TOROSYSTEMS_API AToroPlayerController* GetPlayerController(
		const UObject* ContextObject, TSubclassOf<AToroPlayerController> Class);

	/** Returns the player controller as T, or nullptr if no compatible controller is available. */
	template<typename T = AToroPlayerController>
	[[nodiscard]] static T* Get(const UObject* Context)
	{
		static_assert(TIsDerivedFrom<T, AToroPlayerController>::Value,
			"T must derive from AToroPlayerController");
		return Cast<T>(GetPlayerController(Context, T::StaticClass()));
	}
};
