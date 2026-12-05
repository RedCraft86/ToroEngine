// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GamePlayer/ToroPlayerController.h"
#include "GamePlayer/ToroPlayerCameraManager.h"
#include "Utilities/ToroUtilities.h"
#include "Engine/World.h"

AToroPlayerController::AToroPlayerController()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
	PrimaryActorTick.bTickEvenWhenPaused = true;
	PrimaryActorTick.TickGroup = TG_PrePhysics;
	bShouldPerformFullTickWhenPaused = true;

	PlayerCameraManagerClass = AToroPlayerCameraManager::StaticClass();
}

AToroPlayerController* AToroPlayerController::GetPlayerController(
	const UObject* ContextObject, TSubclassOf<AToroPlayerController> Class)
{
	const UWorld* World = ToroEngine::GetWorld(ContextObject);
	if (!IsValid(World))
	{
		return nullptr;
	}

	AToroPlayerController* FoundObj = World->GetFirstPlayerController<AToroPlayerController>();
	if (!IsValid(FoundObj) || (IsValid(Class) && !FoundObj->IsA(Class)))
	{
		return nullptr;
	}

	return FoundObj;
}
