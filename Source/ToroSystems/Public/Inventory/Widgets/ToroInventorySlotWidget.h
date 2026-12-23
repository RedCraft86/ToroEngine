// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "CommonUserWidget.h"
#include "ToroInventorySlotWidget.generated.h"

class UImage;
class UTextBlock;
class UCommonButtonBase;
class UInventoryBehavior;
class UItemDefinition;

/**
 * Displays one item in the inventory list and lets the player select it.
 * Create and initialize a slot for each item when building the list.
 */
UCLASS(MinimalAPI, Abstract, Blueprintable, BlueprintType)
class UToroInventorySlotWidget final : public UCommonUserWidget
{
	GENERATED_BODY()

public:

	DECLARE_MULTICAST_DELEGATE_OneParam(FOnSelected, const UToroInventorySlotWidget*)

	TOROSYSTEMS_API UToroInventorySlotWidget();

	/** Binds the slot to an inventory item and loads its icon synchronously. Invalid input removes the slot from its parent. */
	TOROSYSTEMS_API void Init(UInventoryBehavior* InInventory, const UItemDefinition* InItem);

	/** Sets selection programmatically. Selecting the slot marks the item as seen. */
	TOROSYSTEMS_API void SetIsSelected(bool bSelected) const;

	/** Returns the represented item, or null before initialization. */
	[[nodiscard]] const UItemDefinition* GetItem() const
	{
		return Item;
	}

	/** Registers listeners that receive this slot when the player selects it. */
	[[nodiscard]] FOnSelected::RegistrationType& GetOnSelected()
	{
		return OnSelectedEvent;
	}

private:

	/** Button used to select the item. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> SelectButton;

	/** Shown while the item is equipped. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UWidget> EquipMarker;

	/** Shown while the item is marked as new. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UWidget> NewMarker;

	/** Displays the item's icon. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UImage> IconImage;

	/** Displays the owned quantity for items that can be held in multiples. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UTextBlock> AmountText;

	UPROPERTY(Transient)
	TObjectPtr<const UItemDefinition> Item;

	FOnSelected OnSelectedEvent;
	TWeakObjectPtr<UInventoryBehavior> Inventory;

	void RefreshStatus() const;
	void OnButtonSelected(bool bSelected) const;
	void OnInventoryChanged(const UItemDefinition* ChangedItem, uint8 OldAmount, uint8 NewAmount) const;
	void OnEquipmentChanged(const UItemDefinition* EquipmentItem) const;

	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
};
