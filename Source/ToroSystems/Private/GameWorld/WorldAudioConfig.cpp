// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameWorld/WorldAudioConfig.h"

UWorldAudioConfig::UWorldAudioConfig()
	: Diegetic(FSoftObjectPath(TEXT("/ToroEngine/Audio/Control/CB_Volume_Diegetic.CB_Volume_Diegetic")))
	, NonDiegetic(FSoftObjectPath(TEXT("/ToroEngine/Audio/Control/CB_Volume_NonDiegetic.CB_Volume_NonDiegetic")))
{
}
