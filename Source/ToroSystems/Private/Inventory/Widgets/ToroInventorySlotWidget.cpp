// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Inventory/Widgets/ToroInventorySlotWidget.h"
#include "Inventory/InventoryBehavior.h"
#include "Inventory/ItemDefinition.h"
#include "Kismet/GameplayStatics.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "CommonButtonBase.h"
#include "Engine/Texture2D.h"

UToroInventorySlotWidget::UToroInventorySlotWidget()
{
}

void UToroInventorySlotWidget::Init(UInventoryBehavior* InInventory, const UItemDefinition* InItem)
{
	if (!IsValid(InInventory) || !IsValid(InItem))
	{
		RemoveFromParent();
		return;
	}

	Inventory = InInventory;
	Item = InItem;

	IconImage->SetBrushFromTexture(Item->Icon.LoadSynchronous());
	Inventory->OnEquipmentChanged().AddUObject(this, &UToroInventorySlotWidget::OnEquipmentChanged);
	Inventory->OnInventoryChanged().AddUObject(this, &UToroInventorySlotWidget::OnInventoryChanged);

	RefreshStatus();
}

void UToroInventorySlotWidget::SetIsSelected(bool bSelected) const
{
	if (bSelected)
	{
		SelectButton->SetIsSelected(true, false);
		if (USoundBase* Sound = Item->SlotSound.LoadSynchronous())
		{
			UGameplayStatics::PlaySound2D(this, Sound);
		}
	}
	else
	{
		SelectButton->ClearSelection();
	}

	if (bSelected && Inventory.IsValid())
	{
		Inventory->MarkItemSeen(Item);
		RefreshStatus();
	}
}

void UToroInventorySlotWidget::RefreshStatus() const
{
	if (!Inventory.IsValid())
	{
		return;
	}

	if (Item->ItemLimit == 1)
	{
		AmountText->SetVisibility(ESlateVisibility::Collapsed);
	}
	else
	{
		AmountText->SetText(FText::AsNumber(Inventory->GetQuantity(Item)));
		AmountText->SetVisibility(ESlateVisibility::HitTestInvisible);
	}

	EquipMarker->SetVisibility(Inventory->GetEquipment() == Item
		? ESlateVisibility::HitTestInvisible
		: ESlateVisibility::Collapsed
	);

	NewMarker->SetVisibility(Inventory->IsNewItem(Item)
		? ESlateVisibility::HitTestInvisible
		: ESlateVisibility::Collapsed
	);
}

void UToroInventorySlotWidget::OnButtonSelected(bool bSelected) const
{
	if (bSelected && Inventory.IsValid())
	{
		OnSelectedEvent.Broadcast(this);
	}
}

void UToroInventorySlotWidget::OnInventoryChanged(const UItemDefinition* ChangedItem, uint8, uint8) const
{
	if (ChangedItem == Item)
	{
		RefreshStatus();
	}
}

void UToroInventorySlotWidget::OnEquipmentChanged(const UItemDefinition* EquipmentItem) const
{
	if ((EquipmentItem == Item && EquipMarker->GetVisibility() == ESlateVisibility::Collapsed)
		|| (!EquipmentItem && EquipMarker->GetVisibility() != ESlateVisibility::Collapsed))
	{
		RefreshStatus();
	}
}

void UToroInventorySlotWidget::NativeConstruct()
{
	Super::NativeConstruct();
	SelectButton->SetIsSelectable(true);
	SelectButton->SetIsInteractableWhenSelected(false);
	SelectButton->OnIsSelectedChanged().RemoveAll(this);
	SelectButton->OnIsSelectedChanged().AddUObject(this, &UToroInventorySlotWidget::OnButtonSelected);
}

void UToroInventorySlotWidget::NativeDestruct()
{
	OnSelectedEvent.Clear();
	if (Inventory.IsValid())
	{
		Inventory->OnInventoryChanged().RemoveAll(this);
		Inventory->OnEquipmentChanged().RemoveAll(this);
	}
	Super::NativeDestruct();
}
