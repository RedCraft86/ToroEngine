// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "GameFlagTypes.generated.h"

UENUM(BlueprintType, meta = (Bitflags, UseEnumValuesAsMaskValuesInEditor = true))
enum class EGameFlagScope : uint8
{
	None		= 0 UMETA(Hidden),
	Session		= 1 << 0,
	GlobalSave	= 1 << 1,
	SlotSave	= 1 << 2
};
ENUM_CLASS_FLAGS(EGameFlagScope);

// TODO: Add IO as actor behavior
