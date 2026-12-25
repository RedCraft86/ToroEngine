// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UObject/Object.h"
#include "UObject/WeakObjectPtrTemplates.h"
#include "GameActionBase.generated.h"

class UWorld;

/**
 * Base class for instanced gameplay actions hosted by a game action list.
 * The host initializes the action with a world and drives its tick and trigger calls.
 */
UCLASS(Abstract, Blueprintable, BlueprintType, EditInlineNew, DefaultToInstanced, CollapseCategories)
class TOROSYSTEMS_API UGameActionBase : public UObject
{
	GENERATED_BODY()

public:

	/** Updates the action with the time in seconds since the previous host tick. */
	virtual void Tick(float DeltaTime);

	/** Executes the action using the supplied object as the source of the request. */
	virtual void Trigger(UObject* Instigator);

	/** Sets the action's world context before running its initialization logic. */
	virtual void Initialize(UWorld& InWorld);

	virtual UWorld* GetWorld() const override;

protected:

	TWeakObjectPtr<UWorld> World;

	/** Runs when the host ticks the action. DeltaTime is measured in seconds. */
	UFUNCTION(BlueprintImplementableEvent, Category = Action, DisplayName = "Tick")
	void ReceiveTick(float DeltaTime);

	/** Runs when the host triggers the action, with the object that initiated it. */
	UFUNCTION(BlueprintImplementableEvent, Category = Action, DisplayName = "Trigger")
	void ReceiveTrigger(UObject* Instigator);

	/** Runs after the host assigns the world context, so Blueprint logic can use world-dependent nodes. */
	UFUNCTION(BlueprintImplementableEvent, Category = Action, DisplayName = "Initialize")
	void ReceiveInitialize();
};
