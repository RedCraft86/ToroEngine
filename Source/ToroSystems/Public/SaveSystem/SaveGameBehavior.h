// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Behaviors/ActorBehaviorBase.h"
#include "Behaviors/ActorBehaviorRef.h"
#include "UObject/WeakObjectPtrTemplates.h"
#include "SaveGameBehavior.generated.h"

class UIdentityBehavior;
class USaveGameSubsystem;

/**
 * Captures and restores the owning actor using the current in-memory save slot.
 * Requires a UIdentityBehavior with a valid identity and attempts to restore a matching record after BeginPlay.
 * Saving the slot to disk is a separate subsystem operation.
 */
UCLASS(MinimalAPI, NotBlueprintable, ClassGroup = (Behaviors), meta = (BlueprintSpawnableComponent))
class USaveGameBehavior : public UActorBehaviorBase
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API USaveGameBehavior();

	/**
	 * Captures the actor's SaveGame properties and eligible behaviors in the current slot.
	 * Returns true if the actor payload was saved, including partial behavior saves.
	 */
	UFUNCTION(BlueprintCallable, Category = Behavior)
	TOROSYSTEMS_API bool CaptureActor();

	/**
	 * Restores the actor's SaveGame properties and eligible behaviors from a matching record in the current slot.
	 * Returns true if the actor payload was applied, including partial behavior restores.
	 */
	UFUNCTION(BlueprintCallable, Category = Behavior)
	TOROSYSTEMS_API bool RestoreActor();

protected:

	/**
	 * Listens to a save request through a delegate by the Subsystem.
	 * Ideally used for save game actors that does not capture states by itself (such as the Player).
	 */
	UPROPERTY(EditAnywhere, Category = Settings)
	bool bListenSaveRequest;

	TActorBehaviorRef<UIdentityBehavior> IdentityRef;
	TWeakObjectPtr<USaveGameSubsystem> SaveSystem;

	void OnSaveRequested();
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
#if WITH_EDITOR
	virtual void GetDependencies(TArray<TPair<FName, const FActorBehaviorRef*>>& References) const override
	{
		ADD_BEHAVIOR_DEPENDENCY(IdentityRef);
	}
#endif
};
