// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "World/ToroWorldSettings.h"
#include "World/WorldPostProcess.h"
#include "Framework/ToroGameMode.h"
#include "Framework/ToroGameInstance.h"
#include "Utilities/ToroUtilities.h"
#include "Engine/World.h"

AToroWorldSettings::AToroWorldSettings()
	: bIsMainWorldSettings(false)
	, GameInstance([WeakThis = TWeakObjectPtr(this)]() -> UToroGameInstance*
	{
		if (WeakThis.IsValid() && WeakThis->bIsMainWorldSettings)
		{
			return UToroGameInstance::Get(WeakThis.Get());
		}
		return nullptr;
	})
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bTickEvenWhenPaused = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
	PrimaryActorTick.TickGroup = TG_DuringPhysics;

	PostProcess = CreateDefaultSubobject<UWorldPostProcess>(TEXT("PostProcess"));

	DefaultGameMode = AToroGameMode::StaticClass();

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
	bIsMainWorldSettings = GetWorld()->GetWorldSettings() == this;
	if (UToroGameInstance* GameInst = GameInstance.Get())
	{
		GameInst->WorldBeginPlay();
	}
}

void AToroWorldSettings::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	if (UToroGameInstance* GameInst = GameInstance.Get())
	{
		GameInst->WorldEndPlay();
	}
}

void AToroWorldSettings::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (UToroGameInstance* GameInst = GameInstance.Get())
	{
		GameInst->WorldTick(DeltaSeconds, GetWorld()->IsPaused());
	}
}
