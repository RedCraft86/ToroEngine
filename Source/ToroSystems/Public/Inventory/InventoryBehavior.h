// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UObject/SoftObjectPtr.h"
#include "Behaviors/ActorBehaviorBase.h"
#include "SaveSystem/SaveSerializeInterface.h"
#include "InventoryBehavior.generated.h"

class AEquipmentActor;
class UItemDefinition;
class UScriptStruct;

/**
 * Tracks an actor's item quantities, unseen items, and equipped item across saves.
 * Bind OnAttachEquipment before equipping an item or restoring saved equipment.
 */
UCLASS(NotBlueprintable, ClassGroup = (Behaviors), meta = (BlueprintSpawnableComponent))
class TOROSYSTEMS_API UInventoryBehavior final : public UActorBehaviorBase, public ISaveSerializeInterface
{
	GENERATED_BODY()

public:

	DECLARE_MULTICAST_DELEGATE_ThreeParams(FOnInventoryChanged, const UItemDefinition*, uint8, uint8);
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnEquipmentChanged, const UItemDefinition*);
	DECLARE_DELEGATE_RetVal_OneParam(bool, FOnAttachEquipment, AEquipmentActor*);

	UInventoryBehavior();

	/** Removes the full requested quantity if available. Removing the last copy unequips the item. */
	UFUNCTION(BlueprintCallable, Category = Inventory)
	bool RemoveItem(const UItemDefinition* Item, uint8 Quantity = 1);

	/**
	 * Adds up to the item's remaining capacity and returns the quantity left over.
	 * @param bViewNow Opens the inventory focused on the item if any copies were added.
	 */
	UFUNCTION(BlueprintCallable, Category = Inventory)
	uint8 AddItem(const UItemDefinition* Item, uint8 Quantity = 1, bool bViewNow = false);

	/** Returns the number of copies held, or zero if the item is absent. */
	UFUNCTION(BlueprintPure, Category = Inventory)
	uint8 GetQuantity(const UItemDefinition* Item) const;

	/** Returns whether the inventory holds at least the requested quantity. */
	UFUNCTION(BlueprintPure, Category = Inventory)
	bool HasItem(const UItemDefinition* Item, uint8 Quantity = 1) const;

	/** Removes the current equipment and returns whether anything was unequipped. */
	UFUNCTION(BlueprintCallable, Category = Inventory)
	bool UnequipItem();

	/** Equips an item held in the inventory if its equipment actor can be spawned and attached. */
	UFUNCTION(BlueprintCallable, Category = Inventory)
	bool EquipItem(const UItemDefinition* Item);

	/** Resolves the currently equipped item synchronously, or returns null if none is available. */
	UFUNCTION(BlueprintPure, Category = Inventory)
	const UItemDefinition* GetEquipment() const;

	/** Starts sustained use of the equipped item if it is idle. */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = Inventory)
	void StartUsingEquipment() const;

	/** Ends active use of the equipped item. */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = Inventory)
	void StopUsingEquipment() const;

	/** Starts and stops equipment use in the same call. */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = Inventory)
	void UseEquipment() const;

	/** Consumes the pending item to focus and returns null if there is no resolvable request. */
	UFUNCTION(BlueprintCallable, Category = Inventory)
	const UItemDefinition* GetOpenItem();

	/** Clears the item's new indicator. */
	UFUNCTION(BlueprintCallable, Category = Inventory)
	void MarkItemSeen(const UItemDefinition* Item);

	/** Returns whether the item is still marked as new. */
	UFUNCTION(BlueprintPure, Category = Inventory)
	bool IsNewItem(const UItemDefinition* Item) const;

	/**
	 * Replaces the output with owned item definitions that can be loaded synchronously.
	 * Results sort by ascending effective priority, then display name.
	 * @param Filter Exact fragment type to require, or null to include all items.
	 */
	void GetItems(TArray<const UItemDefinition*>& OutItems, const UScriptStruct* Filter = nullptr) const;

	/** Registers listeners that receive the changed item, previous quantity, and new quantity. */
	[[nodiscard]] FOnInventoryChanged::RegistrationType& OnInventoryChanged()
	{
		return OnInventoryChangedEvent;
	}

	/** Registers listeners that receive the newly equipped item, or null on unequip. */
	[[nodiscard]] FOnEquipmentChanged::RegistrationType& OnEquipmentChanged()
	{
		return OnEquipmentChangedEvent;
	}

	/** Binds the handler that attaches a newly spawned equipment actor and returns whether attachment succeeded. */
	[[nodiscard]] FOnAttachEquipment::RegistrationType& OnAttachEquipment()
	{
		return OnAttachEquipmentEvent;
	}

protected:

	UPROPERTY(SaveGame)
	TMap<TSoftObjectPtr<const UItemDefinition>, uint8> Items;

	UPROPERTY(SaveGame)
	TSet<TSoftObjectPtr<const UItemDefinition>> NewItems;

	UPROPERTY(SaveGame)
	TSoftObjectPtr<const UItemDefinition> EquipmentItem;

	UPROPERTY(Transient)
	TObjectPtr<AEquipmentActor> EquipmentActor;

	bool bRestoring = false;
	TSoftObjectPtr<const UItemDefinition> OpenItem;
	FOnInventoryChanged OnInventoryChangedEvent;
	FOnEquipmentChanged OnEquipmentChangedEvent;
	FOnAttachEquipment OnAttachEquipmentEvent;

	virtual bool EligibleForSaving() const override { return true; }
	virtual void PreSerialize_Implementation(bool bLoading) override;
	virtual void PostSerialize_Implementation(bool bLoading) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
};
