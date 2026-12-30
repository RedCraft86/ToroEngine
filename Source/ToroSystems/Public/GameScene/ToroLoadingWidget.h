// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UserInterface/Bases/ToroMenuWidget.h"
#include "ToroLoadingWidget.generated.h"

class UImage;
class UWidgetSwitcher;

UCLASS(MinimalAPI, Abstract, Blueprintable, BlueprintType)
class UToroLoadingWidget final : public UToroMenuWidget
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UToroLoadingWidget();

	static TOROSYSTEMS_API UToroLoadingWidget* Push(const UObject* ContextObject);

protected:

	UFUNCTION(BlueprintImplementableEvent)
	void UpdateLoadingInfo(int32 TotalPackages, int32 RemainingPackages, int32 CompletedPackages);

private:

	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UImage> BackgroundImage;

	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UWidgetSwitcher> ScreenSwitcher;

	int32 PeakPackages = -1;
	float TickInterval = 0.0f;

	virtual void NativeOnActivated() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
};
