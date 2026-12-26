// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "GameConditionList.h"
#include "GameConditionBase.h"
#include "GameCondition_Compound.generated.h"

/**
 * Groups child conditions into a single check using a logical operator.
 * Child conditions receive the same instigator as the compound condition.
 */
UCLASS(MinimalAPI, NotBlueprintable, DisplayName = "Compound Condition")
class UGameCondition_Compound final : public UGameConditionBase
{
	GENERATED_BODY()

public:

	UGameCondition_Compound();

private:

	/** How to combine the child condition results. Defaults to AND. */
	UPROPERTY(EditAnywhere, Category = Settings)
	EGameConditionOperator Operator;

	/** Child conditions evaluated in list order. The group passes if no valid children are configured. */
	UPROPERTY(EditAnywhere, Category = Settings)
	FGameConditionList Conditions;

	virtual bool CheckCondition_Implementation() override;
};
