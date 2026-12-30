// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UObject/Interface.h"
#include "ISkyPreset.generated.h"

/**
 * Identifies objects that can be assigned as sky presets in a scene profile.
 */
UINTERFACE(MinimalAPI)
class USkyPreset : public UInterface
{
	GENERATED_BODY()
};

/**
 * Marker interface for provider-specific sky settings.
 * The sky controller interprets the preset's data and decides whether it supports that preset.
 */
class TOROSYSTEMS_API ISkyPreset
{
	GENERATED_BODY()
};
