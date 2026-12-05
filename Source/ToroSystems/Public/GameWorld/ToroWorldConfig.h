// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "ToroWorldConfig.generated.h"

USTRUCT(BlueprintInternalUseOnly, meta = (Hidden))
struct TOROSYSTEMS_API FToroWorldConfig
{
	GENERATED_BODY();

#if WITH_EDITOR
	int32 DisplayPriority = 0;
#endif
};