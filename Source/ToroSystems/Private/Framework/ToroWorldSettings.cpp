// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Framework/ToroWorldSettings.h"
#include "Utilities/ToroUtilities.h"
#include "Engine/World.h"

AToroWorldSettings::AToroWorldSettings()
	: bIsMainLevelSettings(false)
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bTickEvenWhenPaused = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
	PrimaryActorTick.TickGroup = TG_DuringPhysics;

#if WITH_EDITORONLY_DATA
	bIsSpatiallyLoaded = false; // Stop World Partition from unloading this
#endif
	bEnableAutoLODGeneration = false; // Exclude from HLOD
	SetCanBeDamaged(false);
}

AToroWorldSettings* AToroWorldSettings::GetWorldSettings(
	const UObject* ContextObject, TSubclassOf<AToroWorldSettings> Class)
{
	const UWorld* World = ToroEngine::GetWorld(ContextObject);
	if (!IsValid(World))
	{
		return nullptr;
	}

	AToroWorldSettings* FoundObj = Cast<AToroWorldSettings>(World->GetWorldSettings());
	if (!IsValid(FoundObj) || (IsValid(Class) && !FoundObj->IsA(Class)))
	{
		return nullptr;
	}

	return FoundObj;
}

void AToroWorldSettings::BeginPlay()
{
	Super::BeginPlay();
	bIsMainLevelSettings = GetWorld()->GetWorldSettings() == this;
}
}
