// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "SMTransitionInstance.h"
#include "GameConditions/GameConditionList.h"
#include "GameFlowTransition.generated.h"

/**
 * Allows the current game flow state to advance once its task requirements are met
 * and the transition conditions pass.
 */
UCLASS(MinimalAPI, NotBlueprintable, BlueprintType, PrioritizeCategories = (GameFlow))
class UGameFlowTransition final : public USMTransitionInstance
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UGameFlowTransition();

protected:

	/** Combines the transition conditions. Defaults to requiring every condition to pass. */
	UPROPERTY(EditAnywhere, Category = GameFlow)
	EGameConditionOperator Operator = EGameConditionOperator::AND;

	/**
	 * Evaluated after the source state's task requirements are met. Conditions receive the
	 * game flow subsystem as their instigator. A list with no valid conditions passes.
	 */
	UPROPERTY(EditAnywhere, Category = GameFlow)
	FGameConditionList Conditions;

	virtual bool CanEnterTransition_Implementation() const override;
};
