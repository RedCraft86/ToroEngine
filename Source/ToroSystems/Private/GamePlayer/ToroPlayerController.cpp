// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GamePlayer/ToroPlayerController.h"
#include "GamePlayer/ToroPlayerCameraManager.h"
#include "GamePlayer/ToroInputConfig.h"
#include "EnhancedInputSubsystems.h"
#include "Utilities/ToroUtilities.h"
#include "Engine/World.h"

AToroPlayerController::AToroPlayerController()
	: PauseRequests(FRequestSet::Make())
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
	PrimaryActorTick.bTickEvenWhenPaused = true;
	PrimaryActorTick.TickGroup = TG_PrePhysics;
	bShouldPerformFullTickWhenPaused = true;

	PlayerCameraManagerClass = AToroPlayerCameraManager::StaticClass();

#if WITH_EDITORONLY_DATA
	bIsSpatiallyLoaded = false; // Stop World Partition from unloading this
#endif
	bEnableAutoLODGeneration = false; // Exclude from HLOD
	SetCanBeDamaged(false);

	PauseRequests->OnChanged().AddUObject(this, &AToroPlayerController::OnPauseRequestsChanged);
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

UEnhancedInputLocalPlayerSubsystem* AToroPlayerController::GetInputSubsystem() const
{
	return ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
}

void AToroPlayerController::RequestPause(const UObject* Source)
{
	PauseRequests->Add(Source);
}

void AToroPlayerController::ReleasePause(const UObject* Source)
{
	PauseRequests->Remove(Source);
}

void AToroPlayerController::OnPauseRequestsChanged()
{
	SetPause(!PauseRequests->IsEmpty());
}

void AToroPlayerController::BeginPlay()
{
	Super::BeginPlay();

	const FToroInputConfig* InputConfig = FToroInputConfig::Get(this);
	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = GetInputSubsystem();
	if (InputConfig && InputSubsystem)
	{
		InputSubsystem->ClearAllMappings();
		if (const UInputMappingContext* InputMappings = InputConfig->Mappings.LoadSynchronous())
		{
			InputSubsystem->AddMappingContext(InputMappings, 0);
		}
	}
}
