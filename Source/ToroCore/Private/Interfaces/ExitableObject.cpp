// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Interfaces/ExitableObject.h"
#include "Utilities/ToroUtilities.h"

bool IExitableObject::RequestExit(UObject* Target, const UObject* Requester)
{
	return ToroUtilities::Implements<UExitableObject>(Target)
		&& Execute_RequestExit(Target, Requester);
}
