// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserInterface/ToroPlayerHUD.h"
#include "UserInterface/Bases/ToroUserWidget.h"
#include "UserInterface/Bases/ToroAutoWidget.h"
#include "UserInterface/Master/ToroMasterWidget.h"
#include "UserInterface/UserInterfaceConfig.h"
#include "GameFramework/PlayerController.h"
#include "Utilities/ToroUtilities.h"
#include "Utilities/ToroLogging.h"
#include "Engine/World.h"
#include "GameWorld/ToroWorldSettings.h"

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

void AToroPlayerHUD::RemoveWidget(UToroUserWidget* Instance)
{
	if (HasMasterWidget())
	{
		MasterWidget->RemoveWidget(Instance);
	}

	if (UToroAutoWidget* AutoWidget = Cast<UToroAutoWidget>(Instance))
	{
		AutoWidgets.Remove(AutoWidget);
	}
}

// ReSharper disable once CppUE4BlueprintCallableFunctionMayBeConst
UToroUserWidget* AToroPlayerHUD::AddWidget(const TSubclassOf<UToroUserWidget>& Class, EToroWidgetLayer Layer)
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

// ReSharper disable once CppUE4BlueprintCallableFunctionMayBeConst
EToroWidgetInstAddResult AToroPlayerHUD::AddWidgetInstance(UToroUserWidget* Instance, EToroWidgetLayer Layer)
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

UToroAutoWidget* AToroPlayerHUD::GetAutoWidget(TSubclassOf<UToroAutoWidget> Class) const
{
	if (!IsValid(Class))
	{
		return nullptr;
	}

	for (TWeakObjectPtr<UToroAutoWidget> Widget : AutoWidgets)
	{
		if (Widget.IsValid() && Widget->IsA(Class))
		{
			return Widget.Get();
		}
	}

	return nullptr;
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

	const AToroWorldSettings* WorldSettings = AToroWorldSettings::Get(this);
	const FGameplayTag WorldType = IsValid(WorldSettings) ? WorldSettings->GetWorldType() : FGameplayTag::EmptyTag;

	const UUserInterfaceConfig& Cfg = UUserInterfaceConfig::Get();
	AutoWidgets.Reserve(Cfg.AutoWidgets.Num());
	for (const TSoftClassPtr<UToroAutoWidget>& Widget : Cfg.AutoWidgets)
	{
		TSubclassOf<UToroAutoWidget> Class = Widget.LoadSynchronous();
		if (!IsValid(Class) || Class->HasAnyClassFlags(CLASS_Abstract))
		{
			continue;
		}

		const UToroAutoWidget* CDO = Class->GetDefaultObject<UToroAutoWidget>();
		if (!IsValid(CDO))
		{
			continue;
		}

		const FGameplayTagContainer& AllowedWorlds = CDO->GetAutoWorlds();
		if (AllowedWorlds.IsEmpty() || (WorldType.IsValid() && AllowedWorlds.HasTagExact(WorldType)))
		{
			AutoWidgets.Add(Cast<UToroAutoWidget>(AddWidget(Class, CDO->GetAutoLayer())));
		}
	}
}

void AToroPlayerHUD::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	AutoWidgets.Empty();

	if (IsValid(MasterWidget))
	{
		MasterWidget->RemoveFromParent();
	}
	MasterWidget = nullptr;
}
