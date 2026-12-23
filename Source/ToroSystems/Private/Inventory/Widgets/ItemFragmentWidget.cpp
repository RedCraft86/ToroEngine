// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Inventory/Widgets/ItemFragmentWidget.h"
#include "Inventory/InventoryBehavior.h"
#include "Inventory/ItemDefinition.h"

bool UItemFragmentWidget::Init(UInventoryBehavior* InInventory, const UItemDefinition* InItem)
{
	if (!IsValid(InInventory) || !IsValid(InItem))
	{
		RemoveFromParent();
		return false;
	}

	Inventory = InInventory;
	Item = InItem;
	return true;
}
