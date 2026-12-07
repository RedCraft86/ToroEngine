// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserInterface/ToroPlayerHUD.h"
#include "UserInterface/Bases/ToroUserWidget.h"
#include "UserInterface/Master/ToroMasterWidget.h"
#include "UserInterface/UserInterfaceConfig.h"
#include "GameFramework/PlayerController.h"
#include "Utilities/ToroUtilities.h"
#include "Utilities/ToroLogging.h"
#include "Engine/World.h"

AToroPlayerHUD::AToroPlayerHUD()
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

AToroPlayerHUD* AToroPlayerHUD::GetPlayerHUD(
	const UObject* ContextObject, TSubclassOf<AToroPlayerHUD> Class)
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

	AToroPlayerHUD* FoundObj = PC->GetHUD<AToroPlayerHUD>();
	if (!IsValid(FoundObj) || (IsValid(Class) && !FoundObj->IsA(Class)))
	{
		return nullptr;
	}

	return FoundObj;
}

bool AToroPlayerHUD::HasMasterWidget() const
{
	return IsValid(MasterWidget) && MasterWidget->IsInViewport();
}

void AToroPlayerHUD::RemoveWidget(UToroUserWidget* Instance) const
{
	if (HasMasterWidget())
	{
		MasterWidget->RemoveWidget(Instance);
	}
}

UToroUserWidget* AToroPlayerHUD::AddWidget(const TSubclassOf<UToroUserWidget>& Class, EToroWidgetLayer Layer) const
{
	if (!HasMasterWidget())
	{
		TORO_LOG(Error,
			TEXT("Failed to add %s to HUD because the master widget is either null or not on screen."),
			*GetNameSafe(Class)
		);
		return nullptr;
	}

	return MasterWidget->AddWidget(Class, Layer);
}

EToroWidgetInstAddResult AToroPlayerHUD::AddWidgetInstance(UToroUserWidget* Instance, EToroWidgetLayer Layer) const
{
	if (!HasMasterWidget())
	{
		TORO_LOG(Error,
			TEXT("Failed to add %s to HUD because the master widget is either null or not on screen."),
			*GetNameSafe(Instance)
		);
		return EToroWidgetInstAddResult::Unknown;
	}

	return MasterWidget->AddWidget(Instance, Layer);
}

void AToroPlayerHUD::BeginPlay()
{
	APlayerController* PlayerController = GetOwningPlayerController();
	if (IsValid(PlayerController) && PlayerController->IsLocalController())
	{
		MasterWidget = CreateWidget<UToroMasterWidget>(PlayerController);
		if (IsValid(MasterWidget))
		{
			MasterWidget->AddToPlayerScreen();
		}
	}

	Super::BeginPlay();

	if (!HasMasterWidget())
	{
		TORO_LOG(Error, TEXT("Failed to create master widget."));
		return;
	}

	const UUserInterfaceConfig& Cfg = UUserInterfaceConfig::Get();
	for (const TPair<TSoftClassPtr<UToroUserWidget>, EToroWidgetLayer>& Pair : Cfg.AutoWidgets)
	{
		AddWidget(Pair.Key.LoadSynchronous(), Pair.Value);
	}
}

void AToroPlayerHUD::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	if (IsValid(MasterWidget))
	{
		MasterWidget->RemoveFromParent();
	}
	MasterWidget = nullptr;
}
