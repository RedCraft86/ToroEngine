// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "SMTransitionInstance.h"
#include "GameConditions/GameConditionList.h"
#include "DialogueTransitions.generated.h"

/**
 * Base edge whose conditions determine availability for dialogue input.
 */
UCLASS(Abstract, MinimalAPI, NotBlueprintable, BlueprintType, PrioritizeCategories = (Dialogue))
class UDialogueTransitionBase : public USMTransitionInstance
{
	GENERATED_BODY()
	
public:

	TOROSYSTEMS_API UDialogueTransitionBase();

	/** Evaluates the configured conditions in the current dialogue context. */
	TOROSYSTEMS_API bool IsAvailable() const;

protected:

	/** Operator used to combine the transition conditions. */
	UPROPERTY(EditAnywhere, Category = Dialogue)
	EGameConditionOperator Operator = EGameConditionOperator::AND;

	/** Checks that determine whether the transition can be offered and taken. */
	UPROPERTY(EditAnywhere, Category = Dialogue)
	FGameConditionList Conditions;

	virtual bool CanEnterTransition_Implementation() const override;
	virtual void OnTransitionEntered_Implementation() override;
};

/**
 * Advances to a regular dialogue line when the player continues.
 */
UCLASS(MinimalAPI, NotBlueprintable, BlueprintType, DisplayName = "Dialogue Next")
class UDialogueNextTransition final : public UDialogueTransitionBase
{
	GENERATED_BODY()
	
public:

	TOROSYSTEMS_API UDialogueNextTransition();
};

/**
 * Advances to a choice node when the player selects its response.
 */
UCLASS(MinimalAPI, NotBlueprintable, BlueprintType, DisplayName = "Dialogue Choice")
class UDialogueChoiceTransition final : public UDialogueTransitionBase
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UDialogueChoiceTransition();
};
