// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "CoreTypes.h"
#include "Misc/EnumClassFlags.h"
#include "GameFlagTypes.generated.h"

/** Tests which flags are present across the selected scopes. An empty request passes IncludeAll and ExcludeAny. */
UENUM(BlueprintType)
enum class EGameFlagCheckType : uint8
{
	/** Passes when at least one requested flag is present. */
	IncludeAny,

	/** Passes when every requested flag is present. */
	IncludeAll,

	/** Passes when none of the requested flags are present. */
	ExcludeAny,

	/** Passes when at least one requested flag is absent. */
	ExcludeAll
};

/** Storage scope for a flag. Queries can combine scopes to search them together. */
UENUM(BlueprintType, meta = (Bitflags, UseEnumValuesAsMaskValuesInEditor = true))
enum class EGameFlagScope : uint8
{
	/** Selects no scopes. */
	None		= 0 UMETA(Hidden),

	/** Flags held in memory for the current session. */
	Session		= 1 << 0,

	/** Flags stored in the global save and shared across slots. */
	GlobalSave	= 1 << 1,

	/** Flags stored in the current save slot. */
	SlotSave	= 1 << 2
};
ENUM_CLASS_FLAGS(EGameFlagScope);

// TODO: Add IO as actor behavior
