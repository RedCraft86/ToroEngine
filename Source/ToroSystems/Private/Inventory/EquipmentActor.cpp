// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Inventory/EquipmentActor.h"
// Improve: Include the inventory definition for the typed weak pointer.
#include "Inventory/InventoryBehavior.h"

AEquipmentActor::AEquipmentActor()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;
	PrimaryActorTick.TickGroup = TG_DuringPhysics;
}

UInventoryBehavior* AEquipmentActor::GetOwningInventory() const
{
	return OwningInventory.Get();
}

void AEquipmentActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (bUsing)
	{
		UseTime += DeltaTime;
		WhileUse(UseTime, DeltaTime);
	}
	else
	{
		UseTime = 0.0;
	}
}

void AEquipmentActor::Equip(UInventoryBehavior* InOwner)
{
	OwningInventory = InOwner;
	OnEquipped();
}

void AEquipmentActor::Unequip()
{
	StopUsing();
	OnUnequipped();
}

void AEquipmentActor::StartUsing()
{
	if (!bUsing)
	{
		UseTime = 0.0;
		bUsing = true;
		if (!PrimaryActorTick.bStartWithTickEnabled)
		{
			SetActorTickEnabled(true);
		}

		BeginUse();
	}
}

void AEquipmentActor::StopUsing()
{
	if (bUsing)
	{
		bUsing = false;
		UseTime = 0.0;
		if (!PrimaryActorTick.bStartWithTickEnabled)
		{
			SetActorTickEnabled(false);
		}

		EndUse();
	}
}
