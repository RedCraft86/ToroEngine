// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "CommonBorder.h"
#include "ToroBorderStyles.generated.h"

/**
 * Opaque dark panel for menus and modal dialogs.
 */
UCLASS(BlueprintType, Blueprintable, meta = (DisplayName = "ToroBorder: Panel"))
class TOROSYSTEMS_API UToroBorderStylePanel : public UCommonBorderStyle
{
	GENERATED_BODY()

public:

	UToroBorderStylePanel();
};

/**
 * Translucent dark panel for dialogue and in-game HUD content.
 */
UCLASS(BlueprintType, Blueprintable, meta = (DisplayName = "ToroBorder: HUD"))
class TOROSYSTEMS_API UToroBorderStyleHud : public UCommonBorderStyle
{
	GENERATED_BODY()

public:

	UToroBorderStyleHud();
};

/**
 * Soft-edged dark backdrop that improves HUD text readability over gameplay.
 */
UCLASS(BlueprintType, Blueprintable, meta = (DisplayName = "ToroBorder: Text Shadow"))
class TOROSYSTEMS_API UToroBorderStyleTextShadow : public UCommonBorderStyle
{
	GENERATED_BODY()

public:

	UToroBorderStyleTextShadow();
};
