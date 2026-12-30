// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameScene/ISkyController.h"
#include "Utilities/ToroUtilities.h"

bool ISkyController::ApplyPreset_Implementation(float, const UObject*, bool)
{
	return false;
}

bool ISkyController::ApplyPreset(AActor* Target, float Time, const UObject* Preset, bool bCheapMode)
{
	return (Time >= 0.0f || IsValid(Preset))
		&& ToroEngine::Implements<USkyController>(Target)
		&& Execute_ApplyPreset(Target, Time, Preset, bCheapMode);
}
