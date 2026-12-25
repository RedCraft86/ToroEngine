// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Behaviors/Actions/ActionBehaviorBase.h"

UActionBehaviorBase::UActionBehaviorBase()
	: TriggerRef(this, true)
{
	PrimaryComponentTick.bCanEverTick = false;
	bAutoActivate = true;
}

bool UActionBehaviorBase::CanExecuteAction() const
{
	return LockAfter != 0 && IsActive();
}

bool UActionBehaviorBase::ExecuteAction(UObject* Instigator)
{
	if (CanExecuteAction() && OnExecute(Instigator))
	{
		if (LockAfter > 0)
		{
			LockAfter--;
		}

		return true;
	}

	return false;
}

void UActionBehaviorBase::Unlock(int32 NewLimit)
{
	LockAfter = FMath::Max(NewLimit, -1);
}

bool UActionBehaviorBase::OnExecute(UObject*)
{
	return false;
}

void UActionBehaviorBase::OnTriggered(UObject* Instigator)
{
	ExecuteAction(Instigator);
}

void UActionBehaviorBase::BeginPlay()
{
	Super::BeginPlay();
	TriggerRef->OnTriggerStarted().AddUObject(this, &UActionBehaviorBase::OnTriggered);
}

void UActionBehaviorBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	TriggerRef->OnTriggerStarted().RemoveAll(this);
	Super::EndPlay(EndPlayReason);
}
