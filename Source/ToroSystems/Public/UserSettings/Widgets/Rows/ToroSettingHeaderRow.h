// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "ToroSettingRowWidget.h"
#include "ToroSettingHeaderRow.generated.h"

/**
 * Blueprint base for a settings section heading.
 * Initialize it with section metadata to display the heading and its details on hover.
 */
UCLASS(MinimalAPI, Abstract, Blueprintable, BlueprintType, NotPlaceable)
class UToroSettingHeaderRow final : public UToroSettingRowWidget
{
	GENERATED_BODY()
};
