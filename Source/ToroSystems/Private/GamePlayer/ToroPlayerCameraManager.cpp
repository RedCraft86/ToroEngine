// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GamePlayer/ToroPlayerCameraManager.h"
#include "GameFramework/PlayerController.h"
#include "Utilities/ToroUtilities.h"
#include "Engine/World.h"

AToroPlayerCameraManager::AToroPlayerCameraManager()
{
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;
	PrimaryActorTick.TickGroup = TG_DuringPhysics;

#if WITH_EDITORONLY_DATA
	bIsSpatiallyLoaded = false; // Stop World Partition from unloading this
#endif
	bEnableAutoLODGeneration = false; // Exclude from HLOD
	SetCanBeDamaged(false);
}

AToroPlayerCameraManager* AToroPlayerCameraManager::GetPlayerCameraManager(
	const UObject* ContextObject, TSubclassOf<AToroPlayerCameraManager> Class)
{
	const UWorld* World = ToroEngine::GetWorld(ContextObject);
	if (!IsValid(World))
	{
		return nullptr;
	}

	const APlayerController* PC = World->GetFirstPlayerController();
	if (!IsValid(PC))
	{
		return nullptr;
	}

	AToroPlayerCameraManager* FoundObj = Cast<AToroPlayerCameraManager>(PC->PlayerCameraManager);
	if (!IsValid(FoundObj) || (IsValid(Class) && !FoundObj->IsA(Class)))
	{
		return nullptr;
	}

	return FoundObj;
}

void AToroPlayerCameraManager::BeginPlay()
{
	Super::BeginPlay();

	// Start the game faded out.
	SetManualCameraFade(1.0f, FLinearColor::Black, true);

	// Allow Motion Blur and Anti Aliasing to continue working while paused.
	if (UWorld* World = GetWorld())
	{
		World->bIsCameraMoveableWhenPaused = true;
	}
}
