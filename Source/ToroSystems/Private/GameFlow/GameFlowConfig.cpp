// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameFlow/GameFlowConfig.h"
#include "GameWorld/ToroWorldSettings.h"

FGameFlowConfig::FGameFlowConfig()
	: FlowStartDelay(2.0f)
{
}

const FGameFlowConfig* FGameFlowConfig::Get(const UObject* Context)
{
	return AToroWorldSettings::GetConfig<FGameFlowConfig>(Context);
}
