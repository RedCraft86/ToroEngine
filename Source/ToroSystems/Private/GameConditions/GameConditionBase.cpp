// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameConditions/GameConditionBase.h"
#include "Templates/UnrealTemplate.h"
#include "Utilities/ToroUtilities.h"

bool UGameConditionBase::Passes(const UObject* Instigator)
{
	if (IsValid(Instigator))
	{
		InstigatorObj = Instigator;
		const bool bResult = CheckCondition();
		InstigatorObj.Reset();
		return bResult;
	}

	return false;
}

UWorld* UGameConditionBase::GetWorld() const
{
	return InstigatorObj.IsValid()
		? ToroEngine::GetWorld(InstigatorObj.Get())
		: Super::GetWorld();
}

bool UGameConditionBase::CheckCondition_Implementation()
{
	return true;
}

const UObject* UGameConditionBase::GetInstigator() const
{
	return InstigatorObj.Get();
}
