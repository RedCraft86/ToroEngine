// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Templates/SubclassOf.h"
#include "Components/ToroActorComponent.h"
#include "ActorBehaviorBase.generated.h"

class AActor;
class FActorBehaviorRef;

#if WITH_EDITOR
/** Adds a named reference member to the References array inside GetDependencies. */
#define ADD_BEHAVIOR_DEPENDENCY(Property) References.Emplace(TEXT(#Property), &Property);
#endif

/**
 * Base component for behaviors composed on a shared actor.
 * Editor validation allows one behavior per class by default. Native subclasses can customize the
 * duplicate check and expose their behavior references in the Details panel.
 */
UCLASS(Abstract, Blueprintable, BlueprintType, ClassGroup = (Behaviors), PrioritizeCategories = (Settings),
	HideCategories = (Activation, AssetUserData, Replication, ComponentReplication, Variable, Navigation, Cooking),
	meta = (BlueprintSpawnableComponent, ChildCanTick = true))
class TOROSYSTEMS_API UActorBehaviorBase : public UToroActorComponent
{
	GENERATED_BODY()

#if WITH_EDITOR
	friend class FActorBehaviorCustomization;
#endif
public:

	UActorBehaviorBase();

	/** Returns the behavior instance's ID. Templates can have an unset ID. */
	UFUNCTION(BlueprintPure, Category = ActorBehaviors)
	[[nodiscard]] const FGuid& GetBehaviorId() const { return BehaviorId; }

	/** Returns whether this behavior opts into saving. The base implementation opts out. */
	UFUNCTION(BlueprintPure, Category = ActorBehaviors)
	[[nodiscard]] virtual bool EligibleForSaving() const { return false; }

protected:

	/** Persistent instance ID assigned when unset. Editor duplicates receive a fresh ID. */
	UPROPERTY(EditAnywhere, Category = Settings, AdvancedDisplay, meta = (DisplayPriority = -99))
	FGuid BehaviorId;

	virtual void OnConstruction() override;

#if WITH_EDITOR
	/**
	 * Appends named dependencies for the Details panel. Call Super to include inherited dependencies.
	 * Use ADD_BEHAVIOR_DEPENDENCY(Member) for each reference member owned by this behavior.
	 * Consumers borrow the resulting pointers for immediate use.
	 */
	virtual void GetDependencies(TArray<TPair<FName, const FActorBehaviorRef*>>& References) const {}

	/**
	 * Returns the class whose instances and subclasses share a one-per-owner limit in editor validation.
	 * Defaults to this behavior's concrete class. Return nullptr to allow repeated instances.
	 */
	virtual TSubclassOf<UActorBehaviorBase> DuplicateCheckClass() const { return GetClass(); }

	virtual void PostEditImport() override;
	virtual void PostDuplicate(EDuplicateMode::Type DuplicateMode) override;
	virtual EDataValidationResult IsDataValid(FDataValidationContext& Context) const override;

private:

	EDataValidationResult CheckDuplicates(FDataValidationContext& Context) const;
	EDataValidationResult CheckDependencies(FDataValidationContext& Context) const;
#endif
};
