// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "CommonTextBlock.h"
#include "ToroTextStyles.generated.h"

/**
 * Medium-weight heading for menus and dialogs.
 */
UCLASS(BlueprintType, Blueprintable, meta = (DisplayName = "ToroText: Title"))
class TOROSYSTEMS_API UToroTextStyleTitle : public UCommonTextStyle
{
	GENERATED_BODY()

public:

	UToroTextStyleTitle();
};

/**
 * Primary text for dialogue, settings, and button labels.
 */
UCLASS(BlueprintType, Blueprintable, meta = (DisplayName = "ToroText: Body"))
class TOROSYSTEMS_API UToroTextStyleBody : public UCommonTextStyle
{
	GENERATED_BODY()

public:

	UToroTextStyleBody();
};

/**
 * Secondary text for descriptions and version labels.
 */
UCLASS(BlueprintType, Blueprintable, meta = (DisplayName = "ToroText: Muted"))
class TOROSYSTEMS_API UToroTextStyleMuted : public UCommonTextStyle
{
	GENERATED_BODY()

public:

	UToroTextStyleMuted();
};

/**
 * Shadowed text for notifications and subtitles over gameplay.
 */
UCLASS(BlueprintType, Blueprintable, meta = (DisplayName = "ToroText: HUD"))
class TOROSYSTEMS_API UToroTextStyleHud : public UCommonTextStyle
{
	GENERATED_BODY()

public:

	UToroTextStyleHud();
};

/**
 * Yellow text for active controls and keyboard prompts.
 */
UCLASS(BlueprintType, Blueprintable, meta = (DisplayName = "ToroText: Accent"))
class TOROSYSTEMS_API UToroTextStyleAccent : public UCommonTextStyle
{
	GENERATED_BODY()

public:

	UToroTextStyleAccent();
};

/**
 * Muted red text for warnings and destructive actions.
 */
UCLASS(BlueprintType, Blueprintable, meta = (DisplayName = "ToroText: Danger"))
class TOROSYSTEMS_API UToroTextStyleDanger : public UCommonTextStyle
{
	GENERATED_BODY()

public:

	UToroTextStyleDanger();
};

/**
 * Dimmed text for unavailable controls.
 */
UCLASS(BlueprintType, Blueprintable, meta = (DisplayName = "ToroText: Disabled"))
class TOROSYSTEMS_API UToroTextStyleDisabled : public UCommonTextStyle
{
	GENERATED_BODY()

public:

	UToroTextStyleDisabled();
};
