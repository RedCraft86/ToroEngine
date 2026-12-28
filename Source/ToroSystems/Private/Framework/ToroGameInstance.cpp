// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Framework/ToroGameInstance.h"
#include "UserSettings/UserSettingsManager.h"
#include "Utilities/ToroUtilities.h"
#include "Engine/World.h"

UToroGameInstance::UToroGameInstance()
{
}

UToroGameInstance* UToroGameInstance::GetGameInstance(
	const UObject* ContextObject, TSubclassOf<UToroGameInstance> Class)
{
	const UWorld* World = ToroEngine::GetWorld(ContextObject);
	if (!IsValid(World))
	{
		return nullptr;
	}

	UToroGameInstance* FoundObj = World->GetGameInstance<UToroGameInstance>();
	if (!IsValid(FoundObj) || (IsValid(Class) && !FoundObj->IsA(Class)))
	{
		return nullptr;
	}

	return FoundObj;
}

void UToroGameInstance::WorldBeginPlay()
{
	if (UUserSettingsManager* USM = UUserSettingsManager::Get())
	{
		USM->Initialize(*this);
	}

	ReceiveWorldBeginPlay();
}

void UToroGameInstance::WorldTick(float DeltaTime, bool bGamePaused)
{
	ReceiveWorldTick(DeltaTime, bGamePaused);
}

void UToroGameInstance::WorldEndPlay()
{
	ReceiveWorldEndPlay();
}

void UToroGameInstance::Init()
{
	Super::Init();

	if (const USaveGameSubsystem* SaveSystem = USaveGameSubsystem::Get(this))
	{
		SaveSystem->LoadGlobal();
	}
}
