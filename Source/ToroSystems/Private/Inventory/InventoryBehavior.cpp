// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Inventory/InventoryBehavior.h"
#include "Inventory/Widgets/ToroInventoryWidget.h"
#include "Inventory/Fragments/EquipmentItem.h"
#include "Inventory/ItemDefinition.h"
#include "Engine/World.h"

#define TO_SOFT_ITEM(Item) TSoftObjectPtr<const UItemDefinition>(FSoftObjectPath(Item))

UInventoryBehavior::UInventoryBehavior()
{
	BehaviorId = FGuid::NewDeterministicGuid(TEXT("Inventory"));
}

bool UInventoryBehavior::RemoveItem(const UItemDefinition* Item, uint8 Quantity)
{
	if (bRestoring || Quantity == 0 || !HasItem(Item, Quantity))
	{
		return false;
	}

	const TSoftObjectPtr<const UItemDefinition> ItemKey { FSoftObjectPath(Item) };

	const uint8 OldAmount = Items[ItemKey];
	const uint8 NewAmount = static_cast<uint8>(FMath::Max(
		static_cast<int32>(OldAmount) - static_cast<int32>(Quantity),
		0
	));

	if (NewAmount == 0)
	{
		Items.Remove(ItemKey);
		NewItems.Remove(ItemKey);
		if (Item == EquipmentItem)
		{
			UnequipItem();
		}
	}
	else
	{
		Items[ItemKey] = NewAmount;
	}

	OnInventoryChangedEvent.Broadcast(Item, OldAmount, NewAmount);
	return true;
}

uint8 UInventoryBehavior::AddItem(const UItemDefinition* Item, uint8 Quantity, bool bViewNow)
{
	if (bRestoring || !IsValid(Item) || Quantity == 0)
	{
		return Quantity;
	}

	const TSoftObjectPtr<const UItemDefinition> ItemKey { FSoftObjectPath(Item) };

	const uint8 OldAmount = Items.FindRef(ItemKey);
	if (OldAmount >= Item->ItemLimit)
	{
		return Quantity;
	}

	const uint8 NewAmount = static_cast<uint8>(FMath::Min(
		static_cast<int32>(OldAmount) + static_cast<int32>(Quantity),
		static_cast<int32>(Item->ItemLimit)
	));

	Items.Add(ItemKey, NewAmount);
	if (OldAmount == 0)
	{
		NewItems.Add(ItemKey);
	}

	if (bViewNow)
	{
		OpenItem = ItemKey;
		UToroInventoryWidget::Push(this);
	}

	OnInventoryChangedEvent.Broadcast(Item, OldAmount, NewAmount);
	return static_cast<uint8>(Quantity - (NewAmount - OldAmount));
}

uint8 UInventoryBehavior::GetQuantity(const UItemDefinition* Item) const
{
	const uint8* FoundItem = IsValid(Item) ? Items.Find(TO_SOFT_ITEM(Item)) : nullptr;
	return FoundItem ? *FoundItem : 0;
}

bool UInventoryBehavior::HasItem(const UItemDefinition* Item, uint8 Quantity) const
{
	return GetQuantity(Item) >= Quantity;
}

bool UInventoryBehavior::UnequipItem()
{
	if (bRestoring || (EquipmentItem.IsNull() && !IsValid(EquipmentActor)))
	{
		return false;
	}

	if (IsValid(EquipmentActor))
	{
		EquipmentActor->Unequip();
		EquipmentActor->Destroy();
	}
	EquipmentActor = nullptr;
	EquipmentItem.Reset();

	OnEquipmentChangedEvent.Broadcast(nullptr);
	return true;
}

bool UInventoryBehavior::EquipItem(const UItemDefinition* Item)
{
	if (bRestoring || !OnAttachEquipmentEvent.IsBound() || !IsValid(Item) || !HasItem(Item))
	{
		return false;
	}

	if (EquipmentItem == Item)
	{
		return true;
	}

	const FEquipmentItemFragment* Fragment = Item->GetFragment<FEquipmentItemFragment>();
	const TSubclassOf<AEquipmentActor> EquipClass = Fragment ? Fragment->EquipmentClass.LoadSynchronous() : nullptr;
	if (!EquipClass)
	{
		return false;
	}

	FActorSpawnParameters Params;
	Params.Owner = GetOwner();
	Params.Instigator = GetOwner()->GetInstigator();
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	AEquipmentActor* SpawnedActor = GetWorld()->SpawnActor<AEquipmentActor>(
		EquipClass, GetOwner()->GetActorTransform(), Params);
	if (!IsValid(SpawnedActor))
	{
		return false;
	}

	if (!OnAttachEquipmentEvent.Execute(SpawnedActor)
		|| !IsValid(SpawnedActor)) // Invalidated by event
	{
		if (IsValid(SpawnedActor))
		{
			SpawnedActor->Destroy();
		}
		return false;
	}

	UnequipItem();
	SpawnedActor->Equip(this);
	EquipmentActor = SpawnedActor;
	EquipmentItem = TO_SOFT_ITEM(Item);
	OnEquipmentChangedEvent.Broadcast(Item);
	return true;
}

const UItemDefinition* UInventoryBehavior::GetEquipment() const
{
	return EquipmentItem.LoadSynchronous();
}

void UInventoryBehavior::StartUsingEquipment() const
{
	if (EquipmentActor)
	{
		EquipmentActor->StartUsing();
	}
}

void UInventoryBehavior::StopUsingEquipment() const
{
	if (EquipmentActor)
	{
		EquipmentActor->StopUsing();
	}
}

void UInventoryBehavior::UseEquipment() const
{
	StartUsingEquipment();
	StopUsingEquipment();
}

const UItemDefinition* UInventoryBehavior::GetOpenItem()
{
	const UItemDefinition* Item = OpenItem.LoadSynchronous();
	OpenItem.Reset();
	return Item;
}

void UInventoryBehavior::MarkItemSeen(const UItemDefinition* Item)
{
	if (!bRestoring && IsValid(Item))
	{
		NewItems.Remove(TO_SOFT_ITEM(Item));
	}
}

bool UInventoryBehavior::IsNewItem(const UItemDefinition* Item) const
{
	return IsValid(Item) && NewItems.Contains(TO_SOFT_ITEM(Item));
}

void UInventoryBehavior::GetItems(TArray<const UItemDefinition*>& OutItems, const UScriptStruct* Filter) const
{
	OutItems.Empty();
	OutItems.Reserve(Items.Num());
	for (const TPair<TSoftObjectPtr<const UItemDefinition>, uint8>& Pair : Items)
	{
		const UItemDefinition* ItemDef = Pair.Key.LoadSynchronous();
		if (IsValid(ItemDef) && Pair.Value != 0 && (!Filter || ItemDef->HasFragment(Filter)))
		{
			OutItems.Emplace(ItemDef);
		}
	}

	OutItems.Sort([](const UItemDefinition& A, const UItemDefinition& B) -> bool
	{
		const int32 PriorityA = A.GetPriority();
		const int32 PriorityB = B.GetPriority();
		return (PriorityA != PriorityB) ? (PriorityA < PriorityB) : (A.DisplayName.CompareTo(B.DisplayName) < 0);
	});
}

void UInventoryBehavior::PreSerialize_Implementation(bool bLoading)
{
	if (bLoading)
	{
		bRestoring = true;
	}
}

void UInventoryBehavior::PostSerialize_Implementation(bool bLoading)
{
	if (bLoading)
	{
		bRestoring = false;

		const UItemDefinition* SavedEquipment = EquipmentItem.LoadSynchronous();

		UnequipItem();
		EquipItem(SavedEquipment);
	}
}

void UInventoryBehavior::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UnequipItem();
	OnInventoryChangedEvent.Clear();
	OnEquipmentChangedEvent.Clear();
	OnAttachEquipmentEvent.Unbind();
	Super::EndPlay(EndPlayReason);
}

#undef TO_SOFT_ITEM
