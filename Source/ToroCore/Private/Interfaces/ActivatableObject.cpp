// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Interfaces/ActivatableObject.h"
#include "Utilities/ToroUtilities.h"

bool IActivatableObject::GetActiveState(const UObject* Target)
{
	if (ToroUtilities::Implements<UActivatableObject>(Target))
	{
		return Execute_GetActiveState(Target);
	}
	return IsValid(Target);
}

void IActivatableObject::SetActiveState(UObject* Target, bool bNewState)
{
	if (ToroUtilities::Implements<UActivatableObject>(Target))
	{
		Execute_SetActiveState(Target, bNewState);
	}
}
