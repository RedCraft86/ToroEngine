// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "GameFramework/Actor.h"
#include "UObject/SoftObjectPtr.h"
#include "Inventory/ItemFragment.h"
#include "Inventory/Widgets/ItemFragmentWidget.h"
#include "EquipmentItem.generated.h"

class UCommonTextButton;

/**
 * Makes an inventory item equippable by specifying the actor that represents it while equipped.
 */
USTRUCT(BlueprintInternalUseOnly, DisplayName = "Equipment Item")
struct FEquipmentItemFragment final : public FItemFragment
{
	GENERATED_BODY()

	/** Concrete, non-deprecated actor class to spawn when the item is equipped. */
	UPROPERTY(EditAnywhere, Category = Fragment, NoClear, meta = (AllowAbstract = false))
	TSoftClassPtr<class AEquipmentActor> EquipmentClass;

	FEquipmentItemFragment();

#if WITH_EDITOR
	virtual bool Validate(FDataValidationContext& Context) const override;
#endif
};

/**
 * Provides an equip or unequip action in an item's inventory details.
 */
UCLASS(MinimalAPI, Abstract, Blueprintable, BlueprintType)
class UEquipmentItemWidget final : public UItemFragmentWidget
{
	GENERATED_BODY()

	/** Toggles whether this item is equipped and displays the available action. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UCommonTextButton> EquipButton;

	void OnEquipClicked() const;
	void OnEquipmentChanged(const UItemDefinition* NewItem) const;

	virtual void NativeDestruct() override;
	virtual void NativeConstruct() override;
	virtual bool Init(UInventoryBehavior* InInventory, const UItemDefinition* InItem) override;
};

/**
 * Base actor for an equipped inventory item.
 * Override the equipment and use events to implement item-specific behavior.
 */
UCLASS(Abstract, Blueprintable, BlueprintType)
class TOROSYSTEMS_API AEquipmentActor : public AActor
{
	GENERATED_BODY()

	friend class UInventoryBehavior;

public:

	AEquipmentActor();

	/** Returns the inventory that equipped this actor, or null if the inventory is unavailable. */
	UFUNCTION(BlueprintPure, Category = Equipment)
	[[nodiscard]] UInventoryBehavior* GetOwningInventory() const;

	/** Called after the owning inventory is assigned during equip. */
	UFUNCTION(BlueprintNativeEvent, Category = Equipment)
	void OnEquipped();
	virtual void OnEquipped_Implementation() {}

	/** Called during unequip after any active use has ended. */
	UFUNCTION(BlueprintNativeEvent, Category = Equipment)
	void OnUnequipped();
	virtual void OnUnequipped_Implementation() {}

	/** Called when a new use begins. */
	UFUNCTION(BlueprintNativeEvent, Category = Equipment)
	void BeginUse();
	virtual void BeginUse_Implementation() {}

	/**
	 * Called each actor tick during active use.
	 * @param ElapsedTime Seconds elapsed since this use began.
	 * @param DeltaTime Seconds since the previous actor tick.
	 */
	UFUNCTION(BlueprintNativeEvent, Category = Equipment)
	void WhileUse(double ElapsedTime, float DeltaTime);
	virtual void WhileUse_Implementation(double ElapsedTime, float DeltaTime) {}

	/** Called when active use ends, including when the item is unequipped during use. */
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
