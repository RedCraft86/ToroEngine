// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Inventory/Fragments/EquipmentItem.h"
#include "Inventory/InventoryBehavior.h"
#include "Inventory/ItemDefinition.h"
#include "UserInterface/Elements/CommonTextButton.h"
#if WITH_EDITOR
#include "Misc/DataValidation.h"
#endif

FEquipmentItemFragment::FEquipmentItemFragment()
{
	PriorityOffset = -5;
	bHideThumbnail = false;
	DetailWidget = UEquipmentItemWidget::StaticClass();
}

#if WITH_EDITOR
bool FEquipmentItemFragment::Validate(FDataValidationContext& Context) const
{
	const UClass* LoadedClass = EquipmentClass.LoadSynchronous();
	if (!LoadedClass || LoadedClass->HasAnyClassFlags(CLASS_Abstract | CLASS_Deprecated))
	{
		Context.AddError(INVTEXT("Equipment requires a valid, concrete equipment class."));
		return false;
	}
	return true;
}
#endif

void UEquipmentItemWidget::OnEquipClicked() const
{
	if (Inventory.IsValid() && IsValid(Item))
	{
		if (Inventory->GetEquipment() == Item)
		{
			Inventory->UnequipItem();
		}
		else
		{
			Inventory->EquipItem(Item.Get());
		}
	}
}

void UEquipmentItemWidget::OnEquipmentChanged(const UItemDefinition* NewItem) const
{
	if (Inventory.IsValid() && NewItem == Item)
	{
		EquipButton->SetButtonText(NSLOCTEXT("Inventory", "Unequip", "Unequip"));
	}
	else
	{
		EquipButton->SetButtonText(NSLOCTEXT("Inventory", "Equip", "Equip"));
	}
}

void UEquipmentItemWidget::NativeDestruct()
{
	if (Inventory.IsValid())
	{
		Inventory->OnEquipmentChanged().RemoveAll(this);
	}
	Super::NativeDestruct();
}

void UEquipmentItemWidget::NativeConstruct()
{
	Super::NativeConstruct();
	EquipButton->OnClicked().RemoveAll(this);
	EquipButton->OnClicked().AddUObject(this, &UEquipmentItemWidget::OnEquipClicked);
}

bool UEquipmentItemWidget::Init(UInventoryBehavior* InInventory, const UItemDefinition* InItem)
{
	if (Super::Init(InInventory, InItem))
	{
		Inventory->OnEquipmentChanged().AddUObject(this, &UEquipmentItemWidget::OnEquipmentChanged);
		OnEquipmentChanged(Inventory->GetEquipment());
		return true;
	}

	return false;
}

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
