// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameFlags/GameCondition_GameFlag.h"

UGameCondition_GameFlag::UGameCondition_GameFlag()
	: FlagSystem([WeakThis = TWeakObjectPtr(this)]() -> UGameFlagSubsystem*
	{
		return WeakThis.IsValid() ? UGameFlagSubsystem::Get(WeakThis->GetInstigator()) : nullptr;
	})
{
}

bool UGameCondition_GameFlag::CheckCondition_Implementation()
{
	const UGameFlagSubsystem* Subsystem = FlagSystem.Get();
	return IsValid(Subsystem) && Subsystem->CheckFlags(Flags, CheckType, CheckScope);
}
