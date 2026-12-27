// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "ToroGameMenuWidget.h"
#include "UObject/SoftObjectPtr.h"
#include "ToroPauseWidget.generated.h"

/**
 * Pauses play and offers controls to resume, reload, or return to the main menu.
 * Reload and main-menu travel require confirmation in gameplay worlds.
 */
UCLASS(MinimalAPI, Abstract, Blueprintable, BlueprintType)
class UToroPauseWidget final : public UToroGameMenuWidget
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UToroPauseWidget();

	/** Adds the configured pause menu to the player's HUD, or returns null if it could not be added. */
	UFUNCTION(BlueprintCallable, Category = UserInterface,
		DisplayName = "Push Pause Menu", meta = (WorldContext = ContextObject))
	static TOROSYSTEMS_API UToroPauseWidget* Push(const UObject* ContextObject);

private:

	/** Map opened by the main menu button. An unset map leaves the player on the current level. */
	UPROPERTY(EditAnywhere, Category = Widget)
	TSoftObjectPtr<UWorld> MainMenuLevel;

	/** Closes the pause menu and resumes play. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> ResumeButton;

	/** Requests a reload of the current level. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> ReloadButton;

	/** Requests travel to the configured main menu map. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> MainMenuButton;

	void HandleResume();
	void HandleReload();
	void HandleMainMenu();
	void AcceptLevelChange(int32 Option, TSoftObjectPtr<UWorld> Map);

	virtual void NativeConstruct() override;
};
