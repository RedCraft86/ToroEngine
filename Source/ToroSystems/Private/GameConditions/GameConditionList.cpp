// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameConditions/GameConditionList.h"
#include "GameConditions/GameConditionBase.h"

int32 FGameConditionList::NumConditions() const
{
	int32 Count = 0;
	ForEach([&Count](UGameConditionBase&) -> bool
	{
		Count++;
		return true;
	});
	return Count;
}

bool FGameConditionList::Passes(const UObject* Instigator, EGameConditionOperator Operator) const
{
	const bool bNegate = Operator == EGameConditionOperator::NAND || Operator == EGameConditionOperator::NOR;
	const bool bRequireAll = Operator == EGameConditionOperator::AND || Operator == EGameConditionOperator::NAND;

	bool bVisited = false;
	bool bResult = bRequireAll;
	ForEach([&bVisited, &bResult, Instigator, bRequireAll](UGameConditionBase& Condition) -> bool
	{
		bVisited = true;
		bResult = Condition.Passes(Instigator);
		return bResult == bRequireAll;
	});

	return !bVisited || bResult != bNegate;
}

void FGameConditionList::ForEach(TFunctionRef<bool(UGameConditionBase&)> Func) const
{
	for (UGameConditionBase* Condition : Conditions)
	{
		if (!IsValid(Condition))
		{
			continue;
		}

		if (!Func(*Condition))
		{
			break;
		}
	}
}

void FGameConditionList::AddCondition(UObject* Outer, const TSubclassOf<UGameConditionBase>& Class, EObjectFlags Flags)
{
	if (IsValid(Outer) && IsValid(Class)
		&& !Class->HasAnyClassFlags(CLASS_Abstract | CLASS_Deprecated | CLASS_NewerVersionExists))
	{
		Conditions.Add(NewObject<UGameConditionBase>(Outer, Class, NAME_None,
			Outer->GetMaskedFlags(RF_PropagateToSubObjects) | Flags
		));
	}
}
