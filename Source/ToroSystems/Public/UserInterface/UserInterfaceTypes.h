// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UserInterfaceTypes.generated.h"

/**
 * Selects the layer that hosts a widget in the player's master UI.
 * Layers are listed from back to front.
 */
UENUM(BlueprintType)
enum class EToroWidgetLayer : uint8
{
	/** Persistent gameplay UI such as interaction prompts or stamina. Fades out while a menu is displayed. */
	Gameplay	= 0,

	/** Stack for pause, inventory, or settings screens. Displaying a menu hides the Gameplay layer. */
	Menu		= 1,

	/** Stack for confirmations and popups that take input while leaving underlying layers visible. */
	Modal		= 2,

	/** Topmost layer for passive UI such as toasts, notices, and debug text. */
	Overlay		= 3
};

/**
 * Result for a widget being added to a master panel by the instance.
 */
UENUM(BlueprintType)
enum class EToroWidgetInstAddResult : uint8
{
	/** Widget was successfully added. */
	Success,

	/** Failed to add because the same class already exist and the container does not allow duplicates. */
	Duplicate,

	/** Failed to add because the widget was null or invalid. */
	Invalid,

	/** Failed to add for an unknown reason. */
	Unknown
};
