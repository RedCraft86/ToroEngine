// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Blueprint/UserWidgetPool.h"
#include "Input/UIActionBindingHandle.h"
#include "UserInterface/UserInterfaceTypes.h"
#include "UserInterface/Bases/ToroUserWidget.h"
#include "ToroMasterWidgetOverlay.generated.h"

class UOverlay;

/**
 * Hosts full-size Toro user widgets in an overlay.
 * Holds one instance per concrete widget class at a time.
 * The host stays passive unless configured as the gameplay input root.
 */
UCLASS(MinimalAPI, HideDropdown, NotBlueprintable, NotBlueprintType, NotPlaceable)
class UToroMasterWidgetOverlay final : public UToroUserWidget
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UToroMasterWidgetOverlay();

	/** Configures this overlay to request game-only input and mouse capture while active. Call before attaching it. */
	TOROSYSTEMS_API void ConfigureAsGameplayRoot();

	/** Deactivates and removes an instance owned by this overlay, then returns it to the pool. */
	TOROSYSTEMS_API void RemoveWidget(UToroUserWidget* Instance);

	/**
	 * Returns the existing instance of the class, or adds and activates one after initialization.
	 * Returns nullptr if the class is invalid or abstract, or if an instance cannot be obtained.
	 */
	TOROSYSTEMS_API UToroUserWidget* AddWidget(const TSubclassOf<UToroUserWidget>& Class);

	/**
	 * If the same class does not already exist, adds an activates the provided widget instance.
	 * Returns status on whether the addition was successful.
	 */
	TOROSYSTEMS_API EToroWidgetInstAddResult AddWidget(UToroUserWidget* Instance);

private:

	UPROPERTY(Transient)
	TObjectPtr<UOverlay> RootOverlay;

	UPROPERTY(Transient)
	FUserWidgetPool WidgetPool;

	bool bGameplayRoot = false;

	virtual bool Initialize() override;
	virtual void ReleaseSlateResources(bool bReleaseChildren) override;
	virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;
};
