// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Containers/Map.h"
#include "DataAssets/ToroDataAsset.h"
#include "SceneProfile.generated.h"

class UDataLayerAsset;
enum class EDataLayerRuntimeState : uint8;

/**
 * Defines a scene's sky settings and runtime data-layer targets.
 */
UCLASS(MinimalAPI, NotBlueprintable, BlueprintType)
class USceneProfile final : public UToroDataAsset
{
	GENERATED_BODY()

public:

	/** Requests 2D clouds when enabled and volumetric clouds otherwise. Sent with a time or preset request. */
	UPROPERTY(EditAnywhere, Category = Scene)
	bool bCheapSky = false;

	/** Time of day in the sky controller's expected format. Negative values leave the current time unchanged. */
	UPROPERTY(EditAnywhere, Category = Scene)
	float SkyTime = -1;

	/** Optional object implementing ISkyPreset, interpreted by a compatible sky controller in the world. */
	UPROPERTY(EditAnywhere, Category = Scene, meta = (AllowedClasses = "/Script/ToroSystems.SkyPreset"))
	TObjectPtr<UObject> SkyPreset;

	/** Runtime layers to load or activate when applying this profile. */
	UPROPERTY(EditAnywhere, Category = Scene, meta = (InvalidEnumValues = "Unloaded"))
	TMap<TObjectPtr<UDataLayerAsset>, EDataLayerRuntimeState> DataLayers;

	/**
	 * Updates the caller's map of managed layer targets for this profile.
	 * Previously managed layers omitted from this profile are marked Unloaded.
	 */
	TOROSYSTEMS_API void ResolveDataLayers(TMap<TObjectPtr<UDataLayerAsset>, EDataLayerRuntimeState>& Layers) const;

#if WITH_EDITOR
	virtual EDataValidationResult IsDataValid(FDataValidationContext& Context) const override;
#endif
};
