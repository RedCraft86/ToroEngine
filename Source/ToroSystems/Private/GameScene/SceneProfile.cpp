// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameScene/SceneProfile.h"

#include "Misc/DataValidation.h"
#include "WorldPartition/DataLayer/DataLayerAsset.h"
#include "WorldPartition/DataLayer/DataLayerInstance.h"

USceneProfile::USceneProfile()
{
	static ConstructorHelpers::FObjectFinder<USkyCreatorWeatherPreset> OvercastFinder(
		TEXT("/SkyCreator/WeatherPresets/Weather_Overcast_01.Weather_Overcast_01"));
	if (OvercastFinder.Succeeded())
	{
		SkyPreset = OvercastFinder.Object;
	}
}

void USceneProfile::ResolveDataLayers(TMap<TObjectPtr<UDataLayerAsset>, EDataLayerRuntimeState>& Layers) const
{
	for (TPair<TObjectPtr<UDataLayerAsset>, EDataLayerRuntimeState>& Layer : Layers)
	{
		Layer.Value = EDataLayerRuntimeState::Unloaded;
	}

	Layers.Reserve(Layers.Num() + DataLayers.Num());
	for (const TPair<TObjectPtr<UDataLayerAsset>, EDataLayerRuntimeState>& Layer : DataLayers)
	{
		if (IsValid(Layer.Key) && Layer.Value != EDataLayerRuntimeState::Unloaded)
		{
			Layers.Add(Layer.Key, Layer.Value);
		}
	}

	for (auto It = Layers.CreateIterator(); It; ++It)
	{
		if (!IsValid(It.Key()))
		{
			It.RemoveCurrent();
		}
	}
}
