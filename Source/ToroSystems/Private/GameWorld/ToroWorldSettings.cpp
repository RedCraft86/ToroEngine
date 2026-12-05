// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameWorld/ToroWorldSettings.h"
#include "GameWorld/WorldPostProcess.h"
#include "GameWorld/ToroGameMode.h"
#include "Utilities/ToroUtilities.h"
#include "Engine/World.h"
#if WITH_EDITOR
#include "ScopedTransaction.h"
#include "UObject/UObjectIterator.h"
#endif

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

#if WITH_EDITOR && WITH_EDITORONLY_DATA
	(*RefreshConfigsButton).AddUObject(this, &AToroWorldSettings::RefreshWorldConfigs, true);
#endif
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
	bIsMainWorldSettings = GetWorld()->GetWorldSettings() == this;

	Super::BeginPlay();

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

#if WITH_EDITOR
void AToroWorldSettings::PostLoad()
{
	Super::PostLoad();
	RefreshWorldConfigs();
}

void AToroWorldSettings::PostActorCreated()
{
	Super::PostActorCreated();
	RefreshWorldConfigs();
}

void AToroWorldSettings::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);
	if (PropertyChangedEvent.GetPropertyName() == GET_MEMBER_NAME_CHECKED(ThisClass, Configs))
	{
		PruneInvalidConfigs();
	}
}

void AToroWorldSettings::PruneInvalidConfigs()
{
	Configs.RemoveAllSwap([](const TInstancedStruct<FToroWorldConfig>& Config)
	{
		return !Config.IsValid();
	});
}

void AToroWorldSettings::RefreshWorldConfigs(bool bTransactional)
{
	TArray<const UScriptStruct*> MissingTypes;
	const UScriptStruct* BaseStruct = FToroWorldConfig::StaticStruct();
	for (TObjectIterator<UScriptStruct> It; It; ++It)
	{
		const UScriptStruct* Struct = *It;
		if (Struct != BaseStruct && Struct->IsChildOf(BaseStruct))
		{
			if (!Configs.FindByPredicate([Struct](const TInstancedStruct<FToroWorldConfig>& Config)
			{
				return Config.GetScriptStruct() == Struct;
			}))
			{
				MissingTypes.Add(Struct);
			}
		}
	}

	if (MissingTypes.IsEmpty() && !Configs.ContainsByPredicate([](const TInstancedStruct<FToroWorldConfig>& Config)
	{
		return !Config.IsValid();
	}))
	{
		return;
	}

	const FScopedTransaction Transaction(TEXT("ToroWorldSettings"),
		NSLOCTEXT("ToroEngine", "RefreshWorldConfigs", "Refresh World Configs"), this, bTransactional);
	if (bTransactional)
	{
		Modify();
	}

	for (const UScriptStruct* Struct : MissingTypes)
	{
		Configs.Emplace_GetRef().InitializeAsScriptStruct(Struct);
	}

	PruneInvalidConfigs();
}
#endif
