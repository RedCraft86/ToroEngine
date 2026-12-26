// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameConditions/GameCondition_Compound.h"

UGameCondition_Compound::UGameCondition_Compound()
	: Operator(EGameConditionOperator::AND)
{
}

bool UGameCondition_Compound::CheckCondition_Implementation()
{
	return Conditions.Passes(GetInstigator(), Operator);
}
