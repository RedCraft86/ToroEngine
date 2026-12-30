// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameScene/GameSceneSubsystem.h"
#include "GameScene/SceneProfile.h"
#include "GameScene/ISkyPreset.h"
#include "GameScene/ISkyController.h"
#include "WorldPartition/DataLayer/DataLayerAsset.h"
#include "WorldPartition/DataLayer/DataLayerInstance.h"
#include "WorldPartition/DataLayer/DataLayerManager.h"
#include "WorldPartition/WorldPartitionSubsystem.h"
#include "Utilities/ToroUtilities.h"
#include "Utilities/ToroLogging.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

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

	const uint64 RequestId = ++LoadRequestId;
	const FLoadProfileCallback SupersededCallback = MoveTemp(LoadProfileCallback);
	LoadProfileCallback.Unbind();

	ActiveProfile = Profile;
	if (Callback)
	{
		LoadProfileCallback.BindLambda(Callback);
	}

	FTSTicker::GetCoreTicker().RemoveTicker(CheckTimer);
	CheckTimer.Reset();

	SupersededCallback.ExecuteIfBound(false);
	if (RequestId == LoadRequestId)
	{
		ProcessProfile();
	}
}

void UGameSceneSubsystem::ProcessProfile()
{
	if (!IsValid(ActiveProfile))
	{
		return;
	}

	const uint64 RequestId = LoadRequestId;

	TArray<AActor*> SkyControllers;
	UGameplayStatics::GetAllActorsWithInterface(this, USkyController::StaticClass(), SkyControllers);
	for (AActor* Controller : SkyControllers)
	{
		if (ISkyController::ApplyPreset(Controller,
			ActiveProfile->SkyTime,
			ActiveProfile->SkyPreset,
			ActiveProfile->bCheapSky))
		{
			// Leave on the first success
			break;
		}
	}

	ActiveProfile->ResolveDataLayers(DataLayers);

	if (UDataLayerManager* LayerManager = UDataLayerManager::GetDataLayerManager(GetWorld()))
	{
		struct FLayerTarget
		{
			const UDataLayerInstance* Layer;
			EDataLayerRuntimeState State;
			int32 Depth;
		};

		TArray<FLayerTarget> Targets;
		Targets.Reserve(DataLayers.Num());
		for (const auto& [Asset, TargetState] : DataLayers)
		{
			const UDataLayerInstance* Layer = LayerManager->GetDataLayerInstanceFromAsset(Asset);
			if (!Layer)
			{
				TORO_LOG(Warning, TEXT("Could not find scene data layer '%s'."), *GetNameSafe(Asset.Get()));
				continue;
			}

			int32 Depth = 0;
			for (const UDataLayerInstance* Parent = Layer->GetParent(); Parent; Parent = Parent->GetParent())
			{
				Depth++;
			}
			Targets.Add({Layer, TargetState, Depth});
		}

		Targets.Sort([](const FLayerTarget& A, const FLayerTarget& B) { return A.Depth < B.Depth; });
		for (const FLayerTarget& Target : Targets)
		{
			if (LayerManager->GetDataLayerInstanceRuntimeState(Target.Layer) != Target.State)
			{
				if (!LayerManager->SetDataLayerInstanceRuntimeState(Target.Layer, Target.State, true))
				{
					TORO_LOG(Warning, TEXT("Could not set runtime state for scene data layer '%s'."),
						*Target.Layer->GetDataLayerShortName());
				}
				if (RequestId != LoadRequestId)
				{
					return;
				}
			}
		}

		for (const FLayerTarget& Target : Targets)
		{
			if (LayerManager->GetDataLayerInstanceEffectiveRuntimeState(Target.Layer) != Target.State)
			{
				TORO_LOG(Warning,
					TEXT("Scene data layer '%s' did not reach its target state."),
					*Target.Layer->GetDataLayerShortName()
				);
			}
		}
	}
	else if (!DataLayers.IsEmpty())
	{
		TORO_LOG(Warning,
			TEXT("Scene profile '%s' has data layers but the world has no data-layer manager."),
			*GetNameSafe(ActiveProfile.Get())
		);
	}

	if (DataLayers.IsEmpty())
	{
		CheckProfileCompletion(0.0f);
		return;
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

	CheckTimer.Reset();
	ExecuteLoadCallback(true);
	OnLoadingFinishedEvent.Broadcast();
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

bool UGameSceneSubsystem::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	return WorldType == EWorldType::Game || WorldType == EWorldType::PIE;
}
