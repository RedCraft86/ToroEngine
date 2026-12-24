// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Behaviors/ActorBehaviorBase.h"
#include "TriggerBehaviorBase.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTriggerBehaviorStateEvent, AActor*, Instigator);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FTriggerBehaviorTickEvent, AActor*, Instigator, double, ElapsedTime, float, DeltaTime);

/**
 * Base behavior for triggers that run with one instigating actor at a time.
 * Subclasses decide when to start and stop the trigger. An optional limit locks out future starts.
 */
UCLASS(Abstract, MinimalAPI, NotBlueprintable)
class UTriggerBehaviorBase : public UActorBehaviorBase
{
	GENERATED_BODY()

public:

	DECLARE_MULTICAST_DELEGATE_OneParam(FTriggerStateDelegate, AActor*);
	DECLARE_MULTICAST_DELEGATE_ThreeParams(FTriggerTickDelegate, AActor*, double, float);

	TOROSYSTEMS_API UTriggerBehaviorBase();

	/** Returns whether the behavior is active and unlocked. */
	UFUNCTION(BlueprintPure, Category = Behavior)
	[[nodiscard]] TOROSYSTEMS_API bool IsTriggerable() const;

	/** Returns whether the trigger has a valid instigator, including while a hold is pending. */
	UFUNCTION(BlueprintPure, Category = Behavior)
	[[nodiscard]] TOROSYSTEMS_API bool IsTriggered() const;

	/** Returns instigator that triggered this behavior. */
	UFUNCTION(BlueprintPure, Category = Behavior)
	[[nodiscard]] TOROSYSTEMS_API AActor* GetInstigator() const;

	/**
	 * Returns hold progress from 0 to 1.
	 * Returns 0 without a valid instigator and 1 once the hold is complete or no hold is required.
	 */
	UFUNCTION(BlueprintCallable, Category = Behavior)
	[[nodiscard]] TOROSYSTEMS_API float GetHoldPercentage() const;

	/**
	 * Replaces the remaining start count without interrupting the current trigger.
	 * @param NewLimit Positive values set the remaining starts, zero blocks new starts,
	 *                 and negative values allow unlimited starts.
	 */
	UFUNCTION(BlueprintCallable, Category = Behavior)
	TOROSYSTEMS_API void Unlock(int32 NewLimit = -1);

	/** Provides access to the native start event, which passes the instigating actor. */
	[[nodiscard]] FTriggerStateDelegate::RegistrationType& OnTriggerStarted()
	{
		return OnTriggerStartedDelegate;
	}

	/** Registers native end listeners. The event passes nullptr if the instigator is no longer valid. */
	[[nodiscard]] FTriggerStateDelegate::RegistrationType& OnTriggerEnded()
	{
		return OnTriggerEndedDelegate;
	}

	/**
	 * Provides access to the native tick event, which passes the instigator,
	 * elapsed seconds, and tick delta seconds.
	 */
	[[nodiscard]] FTriggerTickDelegate::RegistrationType& WhileTriggered()
	{
		return WhileTriggeredDelegate;
	}

protected:

	/** Seconds the instigator must sustain the trigger before it fires. Zero fires immediately. */
	UPROPERTY(EditAnywhere, Category = Settings, meta = (ClampMin = 0.0f, UIMin = 0.0f, Delta = 0.1f))
	float HoldTime = 0.0f;

	/**
	 * Remaining starts that may fire. A canceled hold consumes no start.
	 * Use -1 for unlimited starts or zero to block them.
	 */
	UPROPERTY(SaveGame, EditAnywhere, Category = Settings, meta = (ClampMin = -1, UIMin = -1))
	int32 LockAfter = -1;

	/** Preserves the remaining start count across saves, including zero when locked. */
	UPROPERTY(EditAnywhere, Category = Settings)
	bool bPersistLock = false;

	/** Fires when the trigger starts, with the instigating actor. */
	UPROPERTY(BlueprintAssignable)
	FTriggerBehaviorStateEvent OnTriggerStartedEvent;

	/** Fires when a started trigger ends. The instigator is None if the actor is no longer valid. */
	UPROPERTY(BlueprintAssignable)
	FTriggerBehaviorStateEvent OnTriggerEndedEvent;

	/**
	 * Fires each tick after the hold is satisfied, with the instigator,
	 * seconds beyond the hold, and tick delta in seconds. 
	 */
	UPROPERTY(BlueprintAssignable)
	FTriggerBehaviorTickEvent WhileTriggeredEvent;

	double ElapsedTime = 0.0;
	bool bStartTriggered = false;
	TWeakObjectPtr<AActor> Instigator;
	FTriggerStateDelegate OnTriggerStartedDelegate;
	FTriggerStateDelegate OnTriggerEndedDelegate;
	FTriggerTickDelegate WhileTriggeredDelegate;

	/**
	 * Accepts a valid instigator for an immediate start or a pending hold.
	 * Returns false if busy, inactive, or locked.
	 */
	UFUNCTION(BlueprintCallable, Category = Behavior)
	bool StartTrigger(AActor* InInstigator);

	/** Cancels a pending hold silently or ends a started trigger and notifies end listeners. */
	UFUNCTION(BlueprintCallable, Category = Behavior)
	void StopTrigger();

	void BroadcastStart();

	virtual bool EligibleForSaving() const override { return bPersistLock; }
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* TickFunc) override;
	virtual void Deactivate() override;

#if WITH_EDITOR
	virtual TSubclassOf<UActorBehaviorBase> DuplicateCheckClass() const override
	{
		return StaticClass();
	}
#endif
};
