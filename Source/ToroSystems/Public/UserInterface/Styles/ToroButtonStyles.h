// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "CommonButtonBase.h"
#include "ToroButtonStyles.generated.h"

/**
 * Dark button with a yellow outline in the selected state.
 */
UCLASS(BlueprintType, Blueprintable, meta = (DisplayName = "ToroButton: Default"))
class TOROSYSTEMS_API UToroButtonStyleDefault : public UCommonButtonStyle
{
	GENERATED_BODY()

public:

	UToroButtonStyleDefault();
};

/**
 * Translucent button for floating menu entries and dialogue choices.
 */
UCLASS(BlueprintType, Blueprintable, meta = (DisplayName = "ToroButton: Floating"))
class TOROSYSTEMS_API UToroButtonStyleFloating : public UCommonButtonStyle
{
	GENERATED_BODY()

public:

	UToroButtonStyleFloating();
};

/**
 * Dark button with red text for destructive actions.
 */
UCLASS(BlueprintType, Blueprintable, meta = (DisplayName = "ToroButton: Danger"))
class TOROSYSTEMS_API UToroButtonStyleDanger : public UCommonButtonStyle
{
	GENERATED_BODY()

public:

	UToroButtonStyleDanger();
};

/**
 * Leaves the button surface and padding to its attached content.
 * Use for buttons whose content provides the visual states.
 */
UCLASS(BlueprintType, Blueprintable, meta = (DisplayName = "ToroButton: Content Only"))
class TOROSYSTEMS_API UToroButtonStyleContentOnly : public UCommonButtonStyle
{
	GENERATED_BODY()

public:

	UToroButtonStyleContentOnly();
};
