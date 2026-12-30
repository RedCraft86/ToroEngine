// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameScene/SceneProfile.h"
#include "SkyCreatorWeatherPreset.h"
#include "UObject/ConstructorHelpers.h"
#include "WorldPartition/DataLayer/DataLayerAsset.h"
#include "WorldPartition/DataLayer/DataLayerInstance.h"
#if WITH_EDITOR
#include "Misc/DataValidation.h"
#endif

USceneProfile::USceneProfile()
{
	static ConstructorHelpers::FObjectFinder<USkyCreatorWeatherPreset> OvercastFinder(
		TEXT("/SkyCreatorPlugin/WeatherPresets/Weather_Overcast_01.Weather_Overcast_01"));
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

#if WITH_EDITOR
EDataValidationResult USceneProfile::IsDataValid(FDataValidationContext& Context) const
{
	EDataValidationResult Result = CombineDataValidationResults(
		Super::IsDataValid(Context), EDataValidationResult::Valid);

	for (const auto& Entry : DataLayers)
	{
		const UDataLayerAsset* Layer = Entry.Key.Get();
		if (!IsValid(Layer))
		{
			Result = EDataValidationResult::Invalid;
			Context.AddError(INVTEXT("A scene profile data-layer entry has no asset."));
		}
		else if (!Layer->IsRuntime())
		{
			Result = EDataValidationResult::Invalid;
			Context.AddError(FText::Format(INVTEXT("Data layer '{0}' must be a runtime data layer."),
				FText::FromString(Layer->GetName())
			));
		}
	}

	return Result;
}
#endif
