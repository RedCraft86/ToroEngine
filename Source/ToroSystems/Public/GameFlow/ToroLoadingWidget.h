// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UserInterface/Bases/ToroMenuWidget.h"
#include "ToroLoadingWidget.generated.h"

class UImage;
class UWidgetSwitcher;

/**
 * Displays a game flow loading screen while the game continues running.
 * Uses the active state's loading image when available and a fallback screen otherwise.
 */
UCLASS(MinimalAPI, Abstract, Blueprintable, BlueprintType)
class UToroLoadingWidget final : public UToroMenuWidget
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UToroLoadingWidget();

	/** Pushes the configured loading widget onto the HUD's menu layer, or returns nullptr if unavailable. */
	static TOROSYSTEMS_API UToroLoadingWidget* Push(const UObject* ContextObject);

protected:

	/**
	 * Reports global async package progress. TotalPackages is the peak pending count observed
	 * during this activation, and CompletedPackages is that peak minus RemainingPackages.
	 * A zero total means progress is indeterminate. Scene readiness is reported separately.
	 */
	UFUNCTION(BlueprintImplementableEvent)
	void UpdateLoadingInfo(int32 TotalPackages, int32 RemainingPackages, int32 CompletedPackages);

private:

	/** Required image widget for the active state's loading artwork. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UImage> BackgroundImage;

	/** Required switcher with the artwork screen at index 0 and fallback screen at index 1. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UWidgetSwitcher> ScreenSwitcher;

	int32 PeakPackages = 0;
	float TickInterval = 0.0f;

	virtual void NativeOnActivated() override;
	virtual void NativeOnDeactivated() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	virtual bool NativeOnHandleBackAction() override { return true; }
};
