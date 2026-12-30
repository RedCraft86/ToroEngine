// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameScene/GameSceneSubsystem.h"
#include "GameScene/SceneProfile.h"
#include "WorldPartition/DataLayer/DataLayerAsset.h"
#include "WorldPartition/DataLayer/DataLayerManager.h"
#include "WorldPartition/WorldPartitionSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "Utilities/ToroUtilities.h"
#include "Utilities/ToroLogging.h"
#include "SkyCreatorActor.h"
#include "Engine/World.h"
#include "GameScene/ToroLoadingWidget.h"

UGameSceneSubsystem* UGameSceneSubsystem::Get(const UObject* Context)
{
	const UWorld* World = ToroEngine::GetWorld(Context);
	return IsValid(World) ? World->GetSubsystem<UGameSceneSubsystem>() : nullptr;
}

void UGameSceneSubsystem::LoadProfile(const USceneProfile* Profile, TFunction<void(bool)> Callback)
{
	if (!IsValid(Profile))
	{
		if (Callback)
		{
			Callback(false);
		}
		return;
	}

	const FLoadProfileCallback SupersededCallback = MoveTemp(LoadProfileCallback);
	LoadProfileCallback.Unbind();

	ActiveProfile = Profile;
	if (Callback)
	{
		LoadProfileCallback.BindLambda(Callback);
	}

	FTSTicker::GetCoreTicker().RemoveTicker(CheckTimer);
	SupersededCallback.ExecuteIfBound(false);
	ProcessProfile();
}

void UGameSceneSubsystem::ProcessProfile()
{
	if (!IsValid(ActiveProfile))
	{
		return;
	}

	if (!SkyCreator.IsValid())
	{
		TORO_LOG(Warning, TEXT("No SkyCreator actor available on the level. Sky preset will not be applied."));
	}
	else if (ActiveProfile->SkyPreset)
	{
		SkyCreator->SetWeatherSettings(ActiveProfile->SkyPreset->GetWeatherPresetSettings());
	}

	ActiveProfile->ResolveDataLayers(DataLayers);

	if (UDataLayerManager* LayerManager = UDataLayerManager::GetDataLayerManager(GetWorld()))
	{
		for (const auto& [Asset, TargetState] : DataLayers)
		{
			const UDataLayerInstance* Layer = LayerManager->GetDataLayerInstanceFromAsset(Asset);
			if (!Layer || (LayerManager->GetDataLayerInstanceRuntimeState(Layer) != TargetState
				&& !LayerManager->SetDataLayerInstanceRuntimeState(Layer, TargetState, true)))
			{
				TORO_LOG(Warning,
					TEXT("Could not set runtime state for scene data layer '%s'."),
					*GetNameSafe(Asset.Get())
				);
			}
		}

		for (const auto& [Asset, TargetState] : DataLayers)
		{
			const UDataLayerInstance* Layer = LayerManager->GetDataLayerInstanceFromAsset(Asset);
			if (Layer && LayerManager->GetDataLayerInstanceRuntimeState(Layer) == TargetState
				&& LayerManager->GetDataLayerInstanceEffectiveRuntimeState(Layer) != TargetState)
			{
				TORO_LOG(Warning,
					TEXT("Scene data layer '%s' cannot reach its target state. Check its parent layers."),
					*GetNameSafe(Asset.Get())
				);
			}
		}
	}

	if (DataLayers.IsEmpty())
	{
		CheckProfileCompletion(0.0f);
		return;
	}

	if (!LoadingWidget.IsValid())
	{
		LoadingWidget = UToroLoadingWidget::Push(this);
	}

	CheckTimer = FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateUObject(
		this, &UGameSceneSubsystem::CheckProfileCompletion
	));
}

bool UGameSceneSubsystem::CheckProfileCompletion(float)
{
	const UWorldPartitionSubsystem* Partition = GetWorld()->GetSubsystem<UWorldPartitionSubsystem>();
	if (!DataLayers.IsEmpty() && Partition && !Partition->IsStreamingCompleted())
	{
		return true;
	}

	ExecuteLoadCallback(true);
	OnLoadingFinishedEvent.Broadcast();
	CheckTimer.Reset();
	if (LoadingWidget.IsValid())
	{
		LoadingWidget->DeactivateWidget();
		LoadingWidget.Reset();
	}
	return false;
}

void UGameSceneSubsystem::ExecuteLoadCallback(bool bSuccess)
{
	if (LoadProfileCallback.IsBound())
	{
		const FLoadProfileCallback Callback = MoveTemp(LoadProfileCallback);
		LoadProfileCallback.Unbind();
		Callback.Execute(bSuccess);
	}
}

void UGameSceneSubsystem::Deinitialize()
{
	FTSTicker::GetCoreTicker().RemoveTicker(CheckTimer);
	LoadProfileCallback.Unbind();
	Super::Deinitialize();
}

void UGameSceneSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);
	SkyCreator = Cast<ASkyCreator>(UGameplayStatics::GetActorOfClass(&InWorld, ASkyCreator::StaticClass()));
}

bool UGameSceneSubsystem::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	return WorldType == EWorldType::Game || WorldType == EWorldType::PIE;
}
