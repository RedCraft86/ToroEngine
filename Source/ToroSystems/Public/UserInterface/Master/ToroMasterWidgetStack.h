// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UserInterface/UserInterfaceTypes.h"
#include "Widgets/CommonActivatableWidgetContainer.h"
#include "ToroMasterWidgetStack.generated.h"

class UToroUserWidget;

/**
 * Displays Toro user widgets as a stack, with the newest entry on top.
 * Multiple instances of the same widget class can be on the stack at once.
 */
UCLASS(MinimalAPI, HideDropdown, NotBlueprintable, NotBlueprintType, NotPlaceable)
class UToroMasterWidgetStack final : public UCommonActivatableWidgetContainerBase
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UToroMasterWidgetStack(const FObjectInitializer& Initializer);

	/**
	 * Removes an instance belonging to this stack.
	 * Removing the active widget transitions to the previous entry, if present.
	 */
	TOROSYSTEMS_API void RemoveWidget(UToroUserWidget* Instance);

	/**
	 * Pushes a widget and transitions to it. Call after the stack's Slate widget is built.
	 * Returns nullptr if the class is invalid or abstract, or if an instance cannot be obtained.
	 */
	TOROSYSTEMS_API UToroUserWidget* AddWidget(const TSubclassOf<UToroUserWidget>& Class);

	/**
	 * Pushes a widget and transitions to it. Call after the stack's Slate widget is built.
	 * Returns status on whether the push was successful.
	 */
	TOROSYSTEMS_API EToroWidgetInstAddResult AddWidget(UToroUserWidget* Instance);

private:

	virtual void OnWidgetAddedToList(UCommonActivatableWidget& AddedWidget) override;
};
