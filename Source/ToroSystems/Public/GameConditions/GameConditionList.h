// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UObject/Object.h"
#include "Templates/Function.h"
#include "Templates/SubclassOf.h"
#include "GameConditionList.generated.h"

class UGameConditionBase;

/** Combines the results of the valid conditions in a list. */
UENUM(BlueprintType)
enum class EGameConditionOperator : uint8
{
	/** Passes when every condition passes. */
	AND,

	/** Passes when at least one condition passes. */
	OR,

	/** Passes when at least one condition fails. */
	NAND,

	/** Passes when every condition fails. */
	NOR,
};

/**
 * Ordered list of instanced conditions for gating a gameplay operation.
 * A list with no valid conditions allows the operation.
 */
USTRUCT(BlueprintType)
struct TOROSYSTEMS_API FGameConditionList final
{
	GENERATED_BODY()

private:
#if WITH_EDITOR
	friend class FGameConditionListCustomization;
#endif

	/** Conditions in evaluation order. Invalid entries are skipped. */
	UPROPERTY(EditAnywhere, Category = Conditions, Instanced)
	TArray<TObjectPtr<UGameConditionBase>> Conditions;

public:

	/** Returns the number of valid condition instances. */
	int32 NumConditions() const;

	/**
	 * Evaluates valid conditions in list order with the supplied instigator.
	 * AND and NAND stop at the first failure. OR and NOR stop at the first success.
	 * A list with no valid conditions passes for every operator.
	 */
	bool Passes(const UObject* Instigator, EGameConditionOperator Operator = EGameConditionOperator::AND) const;

	/** Visits valid conditions in order until the callback returns false. Leave the list intact during traversal. */
	void ForEach(TFunctionRef<bool(UGameConditionBase&)> Func) const;

	/**
	 * Creates and appends a condition under the UObject that owns this list.
	 * Skips invalid owners and invalid, abstract, deprecated, or superseded classes.
	 * @param Flags Additional object flags combined with flags propagated from the owner.
	 */
	void AddCondition(UObject* Outer, const TSubclassOf<UGameConditionBase>& Class, EObjectFlags Flags = RF_NoFlags);
};
