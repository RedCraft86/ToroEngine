// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "ToroUserWidget.h"
#include "Input/UIActionBindingHandle.h"
#include "ToroMenuWidget.generated.h"

/**
 * Base widget for menus and modal screens in the ToroEngine UI.
 * Defaults to menu input, handles Back, and restores focus when reactivated.
 */
UCLASS(Abstract, MinimalAPI, Blueprintable, BlueprintType, NotPlaceable)
class UToroMenuWidget : public UToroUserWidget
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UToroMenuWidget();

protected:

	/** Input configuration used when CommonUI supplies no override. Defaults to menu mode with no mouse capture. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Activation|Input")
	FUIInputConfig InputConfig;

	/** Requests Diegetic Audio (sounds originating from the game world) to be dipped to 50% while this menu is up. */
	UPROPERTY(EditAnywhere, Category = Activation)
	bool bDipDiegeticAudio = true;

	/** Requests a pause from the owning player controller while active. Deactivation releases this menu's request. */
	UPROPERTY(EditAnywhere, Category = Activation)
	bool bPausesGame = false;

	TOROSYSTEMS_API virtual void NativeOnActivated() override;
	TOROSYSTEMS_API virtual void NativeOnDeactivated() override;
	TOROSYSTEMS_API virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;

private:

	void UpdateDiegeticDip() const;
	void UpdatePauseRequest() const;
};
