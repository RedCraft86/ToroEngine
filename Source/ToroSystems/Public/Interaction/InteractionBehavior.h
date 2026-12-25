// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Behaviors/ActorBehaviorBase.h"
#include "InteractionBehavior.generated.h"

class UInteractTriggerBehavior;

/**
 * Lets the owning actor focus and interact with an interaction trigger.
 * Bind a target provider to supply the focused trigger as the actor looks around.
 */
UCLASS(NotBlueprintable, ClassGroup = (Behaviors), meta = (BlueprintSpawnableComponent))
class TOROSYSTEMS_API UInteractionBehavior final : public UActorBehaviorBase
{
	GENERATED_BODY()

public:

	DECLARE_MULTICAST_DELEGATE_OneParam(FOnFocusTargetChanged, const UInteractTriggerBehavior*);
	DECLARE_DELEGATE_RetVal(UInteractTriggerBehavior*, FGetFocusTarget)

	UInteractionBehavior();

	/** Returns whether this actor still owns the trigger, including during a pending hold. */
	UFUNCTION(BlueprintPure, Category = Behavior)
	[[nodiscard]] bool IsInteracting() const;

	/** Returns the focused trigger even before interaction begins, or null if no target is focused. */
	UFUNCTION(BlueprintPure, Category = Behavior)
	[[nodiscard]] const UInteractTriggerBehavior* GetFocusTarget() const;

	/** Attempts to start the focused trigger and returns whether the interaction is active after the call. */
	UFUNCTION(BlueprintCallable, Category = Behavior)
	bool StartInteraction();

	/** Ends the interaction or cancels its pending hold while preserving the focused target. */
	UFUNCTION(BlueprintCallable, Category = Behavior)
	void StopInteraction();

	/** Registers listeners that receive the new focused trigger, or null when focus is lost. */
	[[nodiscard]] FOnFocusTargetChanged::RegistrationType& OnFocusTargetChanged()
	{
		return OnFocusTargetChangedEvent;
	}

	/** Binds the provider polled while active. Return null when there is no target to focus. */
	[[nodiscard]] FGetFocusTarget::RegistrationType& OnGetFocusTarget()
	{
		return OnGetFocusTargetEvent;
	}

private:

	bool bInteracting = false;
	TWeakObjectPtr<UInteractTriggerBehavior> FocusTarget;
	FOnFocusTargetChanged OnFocusTargetChangedEvent;
	FGetFocusTarget OnGetFocusTargetEvent;

	void SetFocusTarget(UInteractTriggerBehavior* NewTarget);

	virtual void Deactivate() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* TickFunc) override;
};
