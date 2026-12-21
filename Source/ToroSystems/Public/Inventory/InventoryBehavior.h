// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Containers/Map.h"
#include "Containers/Set.h"
#include "Containers/Array.h"
#include "Delegates/Delegate.h"
#include "UObject/SoftObjectPtr.h"
#include "Behaviors/ActorBehaviorBase.h"
#include "SaveSystem/SaveSerializeInterface.h"
#include "InventoryBehavior.generated.h"

class AEquipmentActor;
class UItemDefinition;
class UScriptStruct;

/**
 * Stores item stacks, new-item markers, and equipped equipment for one actor.
 * The save system persists item references and quantities. Bind OnAttachEquipment() before
 * equipping or restoring equipment so the owner can attach the spawned actor.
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

	/**
	 * Removes the requested quantity if available.
	 * Removing the last unit also clears its new marker and unequips it.
	 */
	UFUNCTION(BlueprintCallable, Category = Inventory)
	bool RemoveItem(const UItemDefinition* Item, uint8 Quantity = 1);

	/**
	 * Adds up to the stack limit and returns the quantity that overflows. A newly acquired item is marked as new.
	 * @param bActivate Opens the inventory and queues the item for selection.
	 */
	UFUNCTION(BlueprintCallable, Category = Inventory)
	uint8 AddItem(const UItemDefinition* Item, uint8 Quantity = 1, bool bActivate = false);

	/** Returns the quantity held, or zero if the item is absent. */
	UFUNCTION(BlueprintPure, Category = Inventory)
	uint8 GetQuantity(const UItemDefinition* Item) const;

	/** Returns whether the inventory holds at least the requested quantity. */
	UFUNCTION(BlueprintPure, Category = Inventory)
	bool HasItem(const UItemDefinition* Item, uint8 Quantity = 1) const;

	/** Unequips the active item and destroys its equipment actor. Returns false if nothing was unequipped. */
	UFUNCTION(BlueprintCallable, Category = Inventory)
	bool UnequipItem();

	/**
	 * Equips an owned item with an equipment fragment using the bound attachment callback.
	 * The current item is unequipped before the replacement is spawned, so a failed switch can leave the slot empty.
	 */
	UFUNCTION(BlueprintCallable, Category = Inventory)
	bool EquipItem(const UItemDefinition* Item);

	/** Resolves the equipped item's definition, or returns nullptr when none is available. */
	UFUNCTION(BlueprintPure, Category = Inventory)
	const UItemDefinition* GetEquipment() const;

	/** Begins sustained use of the equipped actor, if present. */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = Inventory)
	void StartUsingEquipment() const;

	/** Ends sustained use of the equipped actor, if present. */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = Inventory)
	void StopUsingEquipment() const;

	/** Performs an immediate use by starting and then stopping the equipped actor's use. */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = Inventory)
	void UseEquipment() const;

	/** Consumes the queued menu selection and returns its item, or nullptr if unavailable. */
	UFUNCTION(BlueprintCallable, Category = Inventory)
	const UItemDefinition* GetOpenItem();

	/** Clears the item's new marker. */
	UFUNCTION(BlueprintCallable, Category = Inventory)
	void MarkItemSeen(const UItemDefinition* Item);

	/** Returns whether the item still has its new marker. */
	UFUNCTION(BlueprintPure, Category = Inventory)
	bool IsNewItem(const UItemDefinition* Item) const;

	/**
	 * Replaces OutItems with held definitions sorted by ascending priority, then by display name.
	 * @param Filter Optional exact fragment type required for inclusion.
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = Inventory)
	void GetItems(TArray<const UItemDefinition*>& OutItems, const UScriptStruct* Filter = nullptr) const;

	/** Registers listeners that receive the changed item followed by its previous and current quantities. */
	[[nodiscard]] FOnInventoryChanged::RegistrationType& OnInventoryChanged()
	{
		return OnInventoryChangedEvent;
	}

	/** Registers listeners for equipment changes. Unequipping sends nullptr. */
	[[nodiscard]] FOnEquipmentChanged::RegistrationType& OnEquipmentChanged()
	{
		return OnEquipmentChangedEvent;
	}

	/** Binds the owner callback that attaches a newly spawned equipment actor and returns whether to keep it. */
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
