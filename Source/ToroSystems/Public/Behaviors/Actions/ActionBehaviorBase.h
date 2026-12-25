// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Behaviors/ActorBehaviorRef.h"
#include "Behaviors/ActorBehaviorBase.h"
#include "Behaviors/Triggers/TriggerBehaviorBase.h"
#include "ActionBehaviorBase.generated.h"

/**
 * Base behavior for actions with an optional execution limit.
 * Requires a trigger behavior on the same actor and executes when that trigger starts.
 */
UCLASS(Abstract, MinimalAPI, NotBlueprintable)
class UActionBehaviorBase : public UActorBehaviorBase
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UActionBehaviorBase();

	/** Returns whether the behavior is active and has executions remaining. */
	UFUNCTION(BlueprintPure, Category = Behavior)
	[[nodiscard]] TOROSYSTEMS_API bool CanExecuteAction() const;

	/** Attempts the action with the supplied instigator. Only a successful execution consumes one use. */
	UFUNCTION(BlueprintCallable, Category = Behavior, meta = (DefaultToSelf = Instigator))
	TOROSYSTEMS_API virtual bool ExecuteAction(UObject* Instigator);

	/** Sets the remaining executions. Negative values allow unlimited executions, and zero blocks execution. */
	UFUNCTION(BlueprintCallable, Category = Behavior)
	TOROSYSTEMS_API void Unlock(int32 NewLimit = -1);

protected:

	/** Number of successful executions remaining before locking. Use -1 for unlimited executions. */
	UPROPERTY(SaveGame, EditAnywhere, Category = Settings, meta = (ClampMin = -1, UIMin = -1))
	int32 LockAfter = -1;

	/** Persists the remaining execution count across saves, including zero when locked. */
	UPROPERTY(EditAnywhere, Category = Settings)
	bool bPersistLock = false;

	TActorBehaviorRef<UTriggerBehaviorBase> TriggerRef;

	virtual bool OnExecute(UObject* Instigator);
	void OnTriggered(UObject* Instigator);

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual bool EligibleForSaving() const override { return bPersistLock; }
#if WITH_EDITOR
	virtual TSubclassOf<UActorBehaviorBase> DuplicateCheckClass() const override { return nullptr; }
	virtual void GetDependencies(TArray<TPair<FName, const FActorBehaviorRef*>>& References) const override
	{
		ADD_BEHAVIOR_DEPENDENCY(TriggerRef);
	}
#endif
};
