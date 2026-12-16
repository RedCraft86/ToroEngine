// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserSettings/Widgets/Rows/ToroSettingSliderRow.h"
#include "UserSettings/Registration/EntryTypes/UserSettingSlider.h"
#include "Components/SpinBox.h"
#include "CommonButtonBase.h"

void UToroSettingSliderRow::Init(UToroSettingsWidget* Owner, const FUserSettingEntry* Entry)
{
	if (Entry && Entry->GetMetadata().Type == EUserSettingEntryType::Slider)
	{
		Super::Init(Owner, Entry);
	}
}

void UToroSettingSliderRow::RefreshResetButton() const
{
	const FUserSettingSlider* SliderEntry = SettingEntry
		? static_cast<const FUserSettingSlider*>(SettingEntry)
		: nullptr;
	if (ResetButton && SliderEntry)
	{
		ResetButton->SetIsEnabled(SliderEntry->CanReset() && SliderEntry->DiffersFromDefault());
		ResetButton->SetVisibility(ResetButton->GetIsEnabled() ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	}
}

void UToroSettingSliderRow::OnSliderFinished(float InValue)
{
	const FUserSettingSlider* SliderEntry = SettingEntry
		? static_cast<const FUserSettingSlider*>(SettingEntry)
		: nullptr;
	if (!bRefreshing && SliderEntry)
	{
		SliderEntry->SetValue(InValue);
		RefreshUI();
	}
}

void UToroSettingSliderRow::OnValueEntered(float InValue, ETextCommit::Type)
{
	OnSliderFinished(InValue);
}

void UToroSettingSliderRow::OnSliderChanged(float InValue) const
{
	const FUserSettingSlider* SliderEntry = SettingEntry
		? static_cast<const FUserSettingSlider*>(SettingEntry)
		: nullptr;
	if (!bRefreshing && SliderEntry && SliderEntry->GetSliderType() == EUserSettingSliderType::Live)
	{
		SliderEntry->SetValue(InValue);
		RefreshResetButton();
	}
}

void UToroSettingSliderRow::OnRefreshUI()
{
	TGuardValue<bool> RefreshGuard(bRefreshing, true);
	const FUserSettingSlider* SliderEntry = SettingEntry
		? static_cast<const FUserSettingSlider*>(SettingEntry)
		: nullptr;
	if (!SliderEntry)
	{
		// Collapse without changing the parent's slots during Slate rebuild.
		SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	RefreshResetButton();

	SliderBox->SetMinFractionalDigits(SliderEntry->GetNumDecimals());
	SliderBox->SetMaxFractionalDigits(SliderEntry->GetNumDecimals());
	SliderBox->SetMinValue(SliderEntry->GetMin());
	SliderBox->SetMaxValue(SliderEntry->GetMax());
	SliderBox->SetMinSliderValue(SliderEntry->GetMin());
	SliderBox->SetMaxSliderValue(SliderEntry->GetMax());
	SliderBox->SetDelta(SliderEntry->GetDelta());
	SliderBox->SetAlwaysUsesDeltaSnap(true);
	SliderBox->SetValue(SliderEntry->GetValue());
}

void UToroSettingSliderRow::OnResetClicked()
{
	if (const FUserSettingSlider* SliderEntry = SettingEntry
		? static_cast<const FUserSettingSlider*>(SettingEntry)
		: nullptr)
	{
		SliderEntry->ResetValue();
		Super::OnResetClicked();
	}
}

void UToroSettingSliderRow::NativeConstruct()
{
	Super::NativeConstruct();

	SliderBox->OnEndSliderMovement.RemoveAll(this);
	SliderBox->OnEndSliderMovement.AddDynamic(this, &UToroSettingSliderRow::OnSliderFinished);

	SliderBox->OnValueCommitted.RemoveAll(this);
	SliderBox->OnValueCommitted.AddDynamic(this, &UToroSettingSliderRow::OnValueEntered);

	SliderBox->OnValueChanged.RemoveAll(this);
	SliderBox->OnValueChanged.AddDynamic(this, &UToroSettingSliderRow::OnSliderChanged);
}
