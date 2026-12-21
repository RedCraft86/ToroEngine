// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "CommonUserWidget.h"
#include "Delegates/Delegate.h"
#include "UObject/WeakObjectPtrTemplates.h"
#include "ToroInventorySlotWidget.generated.h"

class UImage;
class UTextBlock;
class UCommonButtonBase;
class UInventoryBehavior;
class UItemDefinition;

/**
 * Blueprint base for one item slot in the inventory menu.
 * Displays the item's icon, stack quantity, and equipped and new-item indicators.
 */
UCLASS(MinimalAPI, Abstract, Blueprintable, BlueprintType)
class UToroInventorySlotWidget final : public UCommonUserWidget
{
	GENERATED_BODY()

public:

	DECLARE_MULTICAST_DELEGATE_OneParam(FOnSelected, const UToroInventorySlotWidget*)

	TOROSYSTEMS_API UToroInventorySlotWidget();

	/** Binds the slot to an item in a live inventory and displays its current status. */
	TOROSYSTEMS_API void Init(UInventoryBehavior* InInventory, const UItemDefinition* InItem);

	/** Updates the selection state. Selecting the slot marks its item as seen while the inventory is valid. */
	TOROSYSTEMS_API void SetIsSelected(bool bSelected) const;

	/** Returns the item definition assigned to this slot, or nullptr before initialization. */
	[[nodiscard]] const UItemDefinition* GetItem() const
	{
		return Item;
	}

	/** Registers listeners for selection through the slot button. */
	[[nodiscard]] FOnSelected::RegistrationType& GetOnSelected()
	{
		return OnSelectedEvent;
	}

private:

	/** Required button that lets the player select this item. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> SelectButton;

	/** Required indicator shown when this item is equipped. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UWidget> EquipMarker;

	/** Required indicator shown until the item is marked as seen. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UWidget> NewMarker;

	/** Required image widget for the item's icon. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UImage> IconImage;

	/** Required text widget for the held quantity of a stackable item. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UTextBlock> AmountText;

	UPROPERTY(Transient)
	TObjectPtr<const UItemDefinition> Item;

	TWeakObjectPtr<UInventoryBehavior> Inventory;
	FOnSelected OnSelectedEvent;

	void RefreshStatus() const;
	void OnButtonSelected(bool bSelected) const;
	void OnInventoryChanged(const UItemDefinition* ChangedItem, uint8 OldAmount, uint8 NewAmount) const;
	void OnEquipmentChanged(const UItemDefinition* EquipmentItem) const;

	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
};
