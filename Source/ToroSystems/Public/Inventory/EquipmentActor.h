// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "GameFramework/Actor.h"
#include "UObject/WeakObjectPtrTemplates.h"
#include "EquipmentActor.generated.h"

class UInventoryBehavior;

/**
 * Base actor for an item's equipped form.
 * The inventory spawns it when the item is equipped and drives its equip and use hooks.
 * Override the hooks in C++ or Blueprint to implement the equipment's behavior.
 */
UCLASS(Abstract, Blueprintable, BlueprintType)
class TOROSYSTEMS_API AEquipmentActor : public AActor
{
	GENERATED_BODY()

	friend class UInventoryBehavior;

public:

	AEquipmentActor();

	/** Returns the inventory associated during equip, or nullptr before equip or after the inventory expires. */
	UFUNCTION(BlueprintPure, Category = Equipment)
	[[nodiscard]] UInventoryBehavior* GetOwningInventory() const;

	/** Runs after the inventory attaches this actor and assigns its owning inventory. */
	UFUNCTION(BlueprintNativeEvent, Category = Equipment)
	void OnEquipped();
	virtual void OnEquipped_Implementation() {}

	/** Runs when the inventory unequips the actor, after ending any active use. */
	UFUNCTION(BlueprintNativeEvent, Category = Equipment)
	void OnUnequipped();
	virtual void OnUnequipped_Implementation() {}

	/** Runs once when a use begins. The inventory can stop the use from this hook. */
	UFUNCTION(BlueprintNativeEvent, Category = Equipment)
	void BeginUse();
	virtual void BeginUse_Implementation() {}

	/**
	 * Runs each tick while the equipment is in use.
	 * @param ElapsedTime Game seconds accumulated since this use began, including the current tick.
	 * @param DeltaTime Game seconds since the last tick.
	 */
	UFUNCTION(BlueprintNativeEvent, Category = Equipment)
	void WhileUse(double ElapsedTime, float DeltaTime);
	virtual void WhileUse_Implementation(double ElapsedTime, float DeltaTime) {}

	/** Runs once when an active use stops, including when the inventory unequips the actor. */
	UFUNCTION(BlueprintNativeEvent, Category = Equipment)
	void EndUse();
	virtual void EndUse_Implementation() {}

protected:

	virtual void Tick(float DeltaTime) override;

private:

	bool bUsing = false;
	double UseTime = 0.0;
	TWeakObjectPtr<UInventoryBehavior> OwningInventory;

	void Equip(UInventoryBehavior* InOwner);
	void Unequip();

	void StartUsing();
	void StopUsing();
};
