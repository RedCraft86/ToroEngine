// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserSettings/Widgets/Rows/ToroSettingActionRow.h"
#include "UserSettings/Registration/EntryTypes/UserSettingAction.h"
#include "CommonButtonBase.h"

void UToroSettingActionRow::Init(UToroSettingsWidget* Owner, const FUserSettingEntry* Entry)
{
	if (Entry && Entry->GetMetadata().Type == EUserSettingEntryType::Action)
	{
		Super::Init(Owner, Entry);
	}
}

void UToroSettingActionRow::OnExecuteClicked() const
{
	if (const FUserSettingAction* ActionEntry = SettingEntry
		? static_cast<const FUserSettingAction*>(SettingEntry)
		: nullptr)
	{
		ActionEntry->Execute();
	}
}

void UToroSettingActionRow::OnRefreshUI()
{
	if (!SettingEntry)
	{
		// Collapse without changing the parent's slots during Slate rebuild.
		SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UToroSettingActionRow::NativeConstruct()
{
	Super::NativeConstruct();
	ExecuteButton->OnClicked().RemoveAll(this);
	ExecuteButton->OnClicked().AddUObject(this, &UToroSettingActionRow::OnExecuteClicked);
}
