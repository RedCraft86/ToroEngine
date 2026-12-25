// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "GameActions/GameActionList.h"
#include "Behaviors/Actions/ActionBehaviorBase.h"
#include "GameActionBehavior.generated.h"

/**
 * Runs a list of instanced game actions when the required trigger on the same actor starts.
 * Initializes the actions at BeginPlay and forwards the component's ticks to them.
 * An execution requires a valid instigator and at least one valid action to count against the limit.
 */
UCLASS(MinimalAPI, NotBlueprintable, ClassGroup = (Behaviors), meta = (BlueprintSpawnableComponent))
class UGameActionBehavior final : public UActionBehaviorBase
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UGameActionBehavior();

protected:

	/** Instanced actions to execute in list order. */
	UPROPERTY(EditAnywhere, Category = Settings)
	FGameActionList Actions;

	virtual bool OnExecute(UObject* Instigator) override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* TickFunc) override;
	virtual void BeginPlay() override;
};
