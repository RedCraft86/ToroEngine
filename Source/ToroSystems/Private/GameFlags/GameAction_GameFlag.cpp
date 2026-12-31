// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameFlags/GameAction_GameFlag.h"
#include "GameFlags/GameFlagSubsystem.h"
#include "Utilities/ToroUtilities.h"
#include "Utilities/ToroLogging.h"
#include "GameFramework/Actor.h"
#include "Engine/World.h"

void UGameAction_GameFlag::Trigger(UObject* Instigator)
{
	if (!Flag.IsValid())
	{
		return;
	}

	const UWorld* WorldPtr = ToroEngine::GetWorld(Instigator);
	if (!IsValid(WorldPtr))
	{
		WorldPtr = GetWorld();
	}

	UGameFlagSubsystem* Subsystem = IsValid(WorldPtr) ? UGameFlagSubsystem::Get(WorldPtr) : nullptr;
	if (!IsValid(Subsystem))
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
