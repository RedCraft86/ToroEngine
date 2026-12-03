// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Camera/PlayerCameraManager.h"
#include "ToroPlayerCameraManager.generated.h"

/**
 * Base player camera manager for the ToroEngine framework.
 */
UCLASS(MinimalAPI, Blueprintable, BlueprintType, meta = (ChildCanTick = true))
class AToroPlayerCameraManager : public APlayerCameraManager
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API AToroPlayerCameraManager();

	/**
	 * Returns the Toro camera manager, or nullptr if no matching manager is available.
	 * @param Class Optional subclass filter. Leave unset to accept any Toro camera manager.
	 */
	UFUNCTION(BlueprintPure, Category = ToroEngine,
		meta = (WorldContext = ContextObject, DeterminesOutputType = Class))
	[[nodiscard]] static TOROSYSTEMS_API AToroPlayerCameraManager* GetPlayerCameraManager(
		const UObject* ContextObject, TSubclassOf<AToroPlayerCameraManager> Class);

	/** Returns the camera manager as T, or nullptr if no compatible manager is available. */
	template<typename T = AToroPlayerCameraManager>
	[[nodiscard]] static T* Get(const UObject* Context)
	{
		static_assert(TIsDerivedFrom<T, AToroPlayerCameraManager>::Value,
			"T must derive from AToroPlayerCameraManager");
		return Cast<T>(GetPlayerCameraManager(Context, T::StaticClass()));
	}

protected:

	virtual void BeginPlay() override;
};
