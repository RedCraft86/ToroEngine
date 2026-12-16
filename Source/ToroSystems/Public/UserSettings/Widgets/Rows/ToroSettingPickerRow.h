// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "ToroSettingRowWidget.h"
#include "ToroSettingPickerRow.generated.h"

class UComboBoxString;
class IUserSettingPicker;

/**
 * Blueprint base for a settings row that displays a picker entry as a drop-down list.
 * The entry supplies the option labels, current selection, and reset behavior.
 */
UCLASS(MinimalAPI, Abstract, Blueprintable, BlueprintType, NotPlaceable)
class UToroSettingPickerRow final : public UToroSettingRowWidget
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API virtual void Init(UToroSettingsWidget* Owner, const FUserSettingEntry* Entry) override;

private:

	/** Required combo box that displays the available choices and their current selection. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UComboBoxString> SelectionBox;

	bool bRefreshing = false;
	const IUserSettingPicker* GetPickerEntry() const;

	UFUNCTION()
	void OnItemSelected(FString Item, ESelectInfo::Type Type);

	virtual void OnRefreshUI() override;
	virtual void OnResetClicked() override;
	virtual void NativeConstruct() override;
};
