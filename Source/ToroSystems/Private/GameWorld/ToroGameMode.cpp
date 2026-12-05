// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameWorld/ToroGameMode.h"
#include "GameWorld/ToroGameState.h"
#include "GamePlayer/ToroPlayerController.h"
#include "GamePlayer/ToroPlayerCharacter.h"
#include "GamePlayer/ToroPlayerState.h"
#include "UserInterface/ToroPlayerHUD.h"
#include "Utilities/ToroUtilities.h"
#include "Engine/World.h"

AToroGameMode::AToroGameMode()
{
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;
	PrimaryActorTick.TickGroup = TG_DuringPhysics;

	GameStateClass = AToroGameState::StaticClass();
	PlayerControllerClass = AToroPlayerController::StaticClass();
	DefaultPawnClass = AToroPlayerCharacter::StaticClass();
	PlayerStateClass = AToroPlayerState::StaticClass();
	HUDClass = AToroPlayerHUD::StaticClass();

#if WITH_EDITORONLY_DATA
	bIsSpatiallyLoaded = false; // Stop World Partition from unloading this
#endif
	bEnableAutoLODGeneration = false; // Exclude from HLOD
	SetCanBeDamaged(false);
}

AToroGameMode* AToroGameMode::GetGameMode(
	const UObject* ContextObject, TSubclassOf<AToroGameMode> Class)
{
	const UWorld* World = ToroEngine::GetWorld(ContextObject);
	if (!IsValid(World))
	{
		return nullptr;
	}

	AToroGameMode* FoundObj = World->GetAuthGameMode<AToroGameMode>();
	if (!IsValid(FoundObj) || (IsValid(Class) && !FoundObj->IsA(Class)))
	{
		return nullptr;
	}

	return FoundObj;
}
