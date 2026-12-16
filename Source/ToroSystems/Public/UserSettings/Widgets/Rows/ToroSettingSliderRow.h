// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "ToroSettingRowWidget.h"
#include "ToroSettingSliderRow.generated.h"

class USpinBox;

/**
 * Blueprint base for a numeric settings row backed by a slider entry.
 * The entry controls whether dragging writes values immediately or waits for the edit to finish.
 */
UCLASS(MinimalAPI, Abstract, Blueprintable, BlueprintType, NotPlaceable)
class UToroSettingSliderRow final : public UToroSettingRowWidget
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API virtual void Init(UToroSettingsWidget* Owner, const FUserSettingEntry* Entry) override;

private:

	/** Required spin box for dragging or entering the setting value. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<USpinBox> SliderBox;

	bool bRefreshing = false;

	void RefreshResetButton() const;
	UFUNCTION() void OnSliderFinished(float InValue);
	UFUNCTION() void OnValueEntered(float InValue, ETextCommit::Type Method);
	UFUNCTION() void OnSliderChanged(float InValue) const;

	virtual void OnRefreshUI() override;
	virtual void OnResetClicked() override;
	virtual void NativeConstruct() override;
};
