// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameFlags/GameAction_GameFlag.h"
#include "Utilities/ToroLogging.h"
#include "GameFramework/Actor.h"

UGameAction_GameFlag::UGameAction_GameFlag()
	: FlagSystem([WeakThis = TWeakObjectPtr(this)]() -> UGameFlagSubsystem*
	{
		return WeakThis.IsValid() ? UGameFlagSubsystem::Get(WeakThis.Get()) : nullptr;
	})
{
}

void UGameAction_GameFlag::Trigger(UObject* Instigator)
{
	UGameFlagSubsystem* Subsystem = FlagSystem.Get();
	if (!Flag.IsValid() || !IsValid(Subsystem))
	{
		return;
	}

	const UObject* OwnerObj = Instigator;
	if (Scope == EGameFlagScope::Session && !OptionalInstigator.IsNull())
	{
		OwnerObj = OptionalInstigator.LoadSynchronous();
		if (!IsValid(OwnerObj))
		{
			TORO_LOG(Warning, TEXT("Cannot change Session flag '%s' because its owner '%s' could not be resolved."),
				*Flag.ToString(), *OptionalInstigator.ToString());
			return;
		}
	}

	if (Operation == EGameActionFlagOperation::Add)
	{
		Subsystem->AddFlag(Flag, Scope, OwnerObj);
	}
	else
	{
		Subsystem->ClearFlag(Flag, Scope, OwnerObj);
	}
}
