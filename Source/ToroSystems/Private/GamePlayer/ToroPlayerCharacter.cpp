// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GamePlayer/ToroPlayerCharacter.h"
#include "Behaviors/Misc/IdentityBehavior.h"
#include "GameFramework/PlayerController.h"
#include "Character/ToroCharacterTags.h"
#include "SaveSystem/SaveGameBehavior.h"
#include "Inventory/InventoryBehavior.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

AToroPlayerCharacter::AToroPlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
	PrimaryActorTick.TickGroup = TG_PrePhysics;

	Identity = CreateDefaultSubobject<UIdentityBehavior>(TEXT("Identity"));
	Identity->SetIdentity(FToroIdentity(ToroCharacterTags::Player.GetTag(), true));

	SaveGame = CreateDefaultSubobject<USaveGameBehavior>(TEXT("SaveGame"));
	SaveGame->bListenSaveRequest = true;

	Inventory = CreateDefaultSubobject<UInventoryBehavior>(TEXT("Inventory"));

#if WITH_EDITORONLY_DATA
	bIsSpatiallyLoaded = false; // Stop World Partition from unloading this
#endif
	bEnableAutoLODGeneration = false; // Exclude from HLOD
	SetCanBeDamaged(false);
}

AToroPlayerCharacter* AToroPlayerCharacter::GetPlayerCharacter(
	const UObject* ContextObject, TSubclassOf<AToroPlayerCharacter> Class)
{
	AToroPlayerCharacter* FoundObj = Cast<AToroPlayerCharacter>(
		UGameplayStatics::GetPlayerPawn(ContextObject, 0));
	if (!IsValid(FoundObj) || (IsValid(Class) && !FoundObj->IsA(Class)))
	{
		return nullptr;
	}

	return FoundObj;
}
