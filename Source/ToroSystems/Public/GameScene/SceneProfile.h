// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "DataAssets/ToroDataAsset.h"
#include "SceneProfile.generated.h"

class USkyCreatorWeatherPreset;
enum class EDataLayerRuntimeState : uint8;

UCLASS(MinimalAPI, NotBlueprintable, BlueprintType)
class USceneProfile final : public UToroDataAsset
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API USceneProfile();

	UPROPERTY(EditAnywhere, Category = Scene)
	TObjectPtr<USkyCreatorWeatherPreset> SkyPreset;

	UPROPERTY(EditAnywhere, Category = Scene, meta = (InvalidEnumValues = "Unloaded"))
	TMap<TObjectPtr<UDataLayerAsset>, EDataLayerRuntimeState> DataLayers;

	TOROSYSTEMS_API void ResolveDataLayers(TMap<TObjectPtr<UDataLayerAsset>, EDataLayerRuntimeState>& Layers) const;
};
