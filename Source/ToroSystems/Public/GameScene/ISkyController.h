// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UObject/Interface.h"
#include "ISkyController.generated.h"

/**
 * Identifies world actors that can apply a scene profile's sky settings.
 */
UINTERFACE(MinimalAPI)
class USkyController : public UInterface
{
	GENERATED_BODY()
};

/**
 * Implement on the actor that applies sky settings for a provider.
 * Scene loading tries controllers until one reports success. Keep controller support
 * unambiguous when multiple controllers are present in a world.
 */
class TOROSYSTEMS_API ISkyController
{
	GENERATED_BODY()

protected:

	/**
	 * Applies the requested sky settings. Return true if the controller handled the request.
	 * @param Time Time of day in the controller's expected format. A negative value leaves the time unchanged.
	 * @param Preset Optional provider-specific preset. A null value leaves the preset unchanged.
	 * @param bCheapMode Requests 2D clouds when true and volumetric clouds when false.
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Activation)
	bool ApplyPreset(float Time, const UObject* Preset, bool bCheapMode);
	virtual bool ApplyPreset_Implementation(float Time, const UObject* Preset, bool bCheapMode);

public:

	/**
	 * Dispatches the sky settings to the target controller and returns whether it handled them.
	 * Requires a nonnegative Time or a valid Preset. bCheapMode alone does not trigger dispatch.
	 */
	static bool ApplyPreset(AActor* Target, float Time, const UObject* Preset, bool bCheapMode);
};
