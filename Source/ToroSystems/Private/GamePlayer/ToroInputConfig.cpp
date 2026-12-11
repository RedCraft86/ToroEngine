// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GamePlayer/ToroInputConfig.h"
#include "GameWorld/ToroWorldSettings.h"

FToroInputConfig::FToroInputConfig()
{
	Mappings = FSoftObjectPath(TEXT("/ToroEngine/Inputs/IMC_ToroInputMappings.IMC_ToroInputMappings"));
	PauseAction = FSoftObjectPath(TEXT("/ToroEngine/Inputs/IA_ToroBackInput.IA_ToroBackInput"));
}

const FToroInputConfig* FToroInputConfig::Get(const UObject* Context)
{
	return AToroWorldSettings::GetConfig<FToroInputConfig>(Context);
}
