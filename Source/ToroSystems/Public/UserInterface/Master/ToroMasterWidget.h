// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Blueprint/UserWidget.h"
#include "UserInterface/UserInterfaceTypes.h"
#include "ToroMasterWidget.generated.h"

class UOverlay;
class UToroUserWidget;
class UToroMasterWidgetStack;
class UToroMasterWidgetOverlay;
class UCommonActivatableWidget;

/**
 * Hosts a player's Gameplay, Menu, Modal, and Overlay widget layers.
 * Gameplay and Overlay reuse an existing instance of the same widget class.
 * Menu and Modal are stacks that allow multiple instances of a class.
 * 
 * Gameplay fades out while a menu is displayed and fades back in when the
 * menu stack empties. Camera fades dim Gameplay and Menu and suppress pointer
 * input while those layers are fading out. Modal and Overlay remain available.
 */
UCLASS(MinimalAPI, HideDropdown, NotBlueprintable, NotBlueprintType, NotPlaceable)
class UToroMasterWidget final : public UUserWidget
{
	GENERATED_BODY()

public:

	/** Requests removal of a widget from whichever layer owns it. */
	TOROSYSTEMS_API void RemoveWidget(UToroUserWidget* Instance) const;

	/**
	 * Adds a concrete user widget to the selected layer and returns the instance.
	 * Returns nullptr if the class or layer is invalid, or if an instance cannot be obtained.
	 */
	TOROSYSTEMS_API UToroUserWidget* AddWidget(const TSubclassOf<UToroUserWidget>& Class, EToroWidgetLayer Layer) const;

	/** Adds a concrete user widget instance to the selected layer and returns the status. */
	TOROSYSTEMS_API EToroWidgetInstAddResult AddWidget(UToroUserWidget* Instance, EToroWidgetLayer Layer) const;

private:

	UPROPERTY(Transient)
	TObjectPtr<UOverlay> FadeOverlay;

	UPROPERTY(Transient)
	TObjectPtr<UToroMasterWidgetOverlay> GameplayLayer;

	UPROPERTY(Transient)
	TObjectPtr<UToroMasterWidgetStack> MenuLayer;

	UPROPERTY(Transient)
	TObjectPtr<UToroMasterWidgetStack> ModalLayer;

	UPROPERTY(Transient)
	TObjectPtr<UToroMasterWidgetOverlay> OverlayLayer;

	void OnMenuChanged(UCommonActivatableWidget* Widget) const;

	virtual bool Initialize() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
};
