// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Containers/Map.h"
#include "DataAssets/ToroDataAsset.h"
#include "SceneProfile.generated.h"

class UDataLayerAsset;
class USkyCreatorWeatherPreset;
enum class EDataLayerRuntimeState : uint8;

/**
 * Defines a scene's Sky Creator weather preset and runtime data-layer targets.
 */
UCLASS(MinimalAPI, NotBlueprintable, BlueprintType)
class USceneProfile final : public UToroDataAsset
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API USceneProfile();

	/** Weather preset to apply. Defaults to Sky Creator's Weather_Overcast_01 preset when available. */
	UPROPERTY(EditAnywhere, Category = Scene)
	TObjectPtr<USkyCreatorWeatherPreset> SkyPreset;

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
