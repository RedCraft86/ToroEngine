// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "CommonUserWidget.h"
#include "ItemFragmentWidget.generated.h"

class UInventoryBehavior;
class UItemDefinition;

/**
 * Base widget for displaying a fragment in an item's inventory details.
 * The inventory panel initializes each widget with the inventory and the item being viewed.
 */
UCLASS(MinimalAPI, Abstract, Blueprintable, BlueprintType)
class UItemFragmentWidget : public UCommonUserWidget
{
	GENERATED_BODY()

public:

	/**
	 * Initializes the widget for the supplied inventory and item.
	 * The base implementation removes the widget from its parent and returns false if either is invalid.
	 * Overrides should call the base implementation and continue only if it returns true.
	 */
	TOROSYSTEMS_API virtual bool Init(UInventoryBehavior* InInventory, const UItemDefinition* InItem);

protected:

	UPROPERTY(Transient)
	TWeakObjectPtr<UInventoryBehavior> Inventory;

	UPROPERTY(Transient)
	TObjectPtr<const UItemDefinition> Item;
};
