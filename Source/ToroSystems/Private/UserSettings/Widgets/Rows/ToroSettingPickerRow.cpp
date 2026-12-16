// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserSettings/Widgets/Rows/ToroSettingPickerRow.h"
#include "UserSettings/Registration/EntryTypes/UserSettingPicker.h"
#include "Components/ComboBoxString.h"
#include "CommonButtonBase.h"

void UToroSettingPickerRow::Init(UToroSettingsWidget* Owner, const FUserSettingEntry* Entry)
{
	if (Entry && Entry->GetMetadata().Type == EUserSettingEntryType::Picker)
	{
		Super::Init(Owner, Entry);
	}
}

const IUserSettingPicker* UToroSettingPickerRow::GetPickerEntry() const
{
	return SettingEntry ? SettingEntry->AsPicker() : nullptr;
}

void UToroSettingPickerRow::OnItemSelected(FString, ESelectInfo::Type Type)
{
	const IUserSettingPicker* PickerEntry = GetPickerEntry();
	if (!bRefreshing && SelectionBox && PickerEntry && Type != ESelectInfo::Direct)
	{
		PickerEntry->SelectIndex(SelectionBox->GetSelectedIndex());
		RefreshUI();
	}
}

void UToroSettingPickerRow::OnRefreshUI()
{
	TGuardValue<bool> RefreshGuard(bRefreshing, true);
	const IUserSettingPicker* PickerEntry = GetPickerEntry();
	if (!PickerEntry)
	{
		// Collapse without changing the parent's slots during Slate rebuild.
		SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	if (ResetButton)
	{
		ResetButton->SetIsEnabled(PickerEntry->CanResetSelection());
		ResetButton->SetVisibility(ResetButton->GetIsEnabled() ? ESlateVisibility::Visible: ESlateVisibility::Hidden);
	}

	SelectionBox->ClearOptions();
	for (int32 i = 0; i < PickerEntry->GetOptionCount(); i++)
	{
		SelectionBox->AddOption(PickerEntry->GetOptionLabel(i).ToString());
	}
	SelectionBox->SetSelectedIndex(PickerEntry->GetSelectedIndex());
}

void UToroSettingPickerRow::OnResetClicked()
{
	if (const IUserSettingPicker* PickerEntry = GetPickerEntry())
	{
		PickerEntry->ResetSelection();
		Super::OnResetClicked();
	}
}

void UToroSettingPickerRow::NativeConstruct()
{
	Super::NativeConstruct();

	SelectionBox->OnSelectionChanged.RemoveAll(this);
	SelectionBox->OnSelectionChanged.AddDynamic(this, &UToroSettingPickerRow::OnItemSelected);
}
