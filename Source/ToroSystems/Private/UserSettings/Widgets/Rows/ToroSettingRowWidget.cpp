// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserSettings/Widgets/Rows/ToroSettingRowWidget.h"
#include "UserSettings/Widgets/ToroSettingsWidget.h"
#include "UserSettings/Registration/EntryTypes/UserSettingEntry.h"
#include "UserSettings/UserSettingsManager.h"
#include "Framework/Application/SlateApplication.h"
#include "Components/TextBlock.h"
#include "CommonButtonBase.h"

UToroSettingRowWidget::UToroSettingRowWidget()
	: bShowingMetadata(false)
	, bDanglingMetadata(false)
{
	SetVisibilityInternal(ESlateVisibility::Visible);
}

void UToroSettingRowWidget::Reset()
{
	if (OwnerWidget.IsValid() && OwnerWidget->UserSettings.IsValid())
	{
		OwnerWidget->UserSettings->GetOnUIUpdate().RemoveAll(this);
	}

	bDanglingMetadata = false;
	SetShowMetadata(false);
	OwnerWidget.Reset();
	SettingEntry = nullptr;
}

void UToroSettingRowWidget::Init(UToroSettingsWidget* Owner, const FUserSettingMetadata& Metadata)
{
	if (IsValid(Owner) && Owner->UserSettings.IsValid())
	{
		OwnerWidget = Owner;
		EntryData = Metadata;
		Owner->SettingRows.Add(this);
		Owner->UserSettings->GetOnUIUpdate().AddUniqueDynamic(this, &UToroSettingRowWidget::RefreshUI);
		NameBlock->SetText(Metadata.DisplayName);
	}
}

void UToroSettingRowWidget::Init(UToroSettingsWidget* Owner, const FUserSettingEntry* Entry)
{
	if (IsValid(Owner) && Entry)
	{
		Init(Owner, Entry->GetMetadata());
		SettingEntry = Entry;
	}
}

void UToroSettingRowWidget::RefreshUI()
{
	if (SettingEntry)
	{
		SetVisibility(SettingEntry->IsAvailable() ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}

	OnRefreshUI();
}

void UToroSettingRowWidget::OnResetClicked()
{
	RefreshUI();
}

void UToroSettingRowWidget::NativeConstruct()
{
	Super::NativeConstruct();
	if (ResetButton)
	{
		ResetButton->OnClicked().RemoveAll(this);
		ResetButton->OnClicked().AddUObject(this, &UToroSettingRowWidget::OnResetClicked);
	}
	RefreshUI();
}

void UToroSettingRowWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	if (bDanglingMetadata && !MyGeometry.IsUnderLocation(FSlateApplication::Get().GetCursorPos()))
	{
		SetShowMetadata(false);
	}
}

void UToroSettingRowWidget::NativeOnMouseEnter(const FGeometry& Geometry, const FPointerEvent& Event)
{
	Super::NativeOnMouseEnter(Geometry, Event);
	bDanglingMetadata = false;
	SetShowMetadata(true);
}

void UToroSettingRowWidget::NativeOnMouseLeave(const FPointerEvent& Event)
{
	Super::NativeOnMouseLeave(Event);
	if (GetCachedGeometry().IsUnderLocation(Event.GetScreenSpacePosition()))
	{
		bDanglingMetadata = true;
	}
	else
	{
		SetShowMetadata(false);
	}
}

void UToroSettingRowWidget::SetShowMetadata(bool bHovered)
{
	if (bShowingMetadata != bHovered)
	{
		bShowingMetadata = bHovered;
		if (OwnerWidget.IsValid())
		{
			if (bHovered)
			{
				OwnerWidget->MetadataStack->Add(this, EntryData);
			}
			else
			{
				bDanglingMetadata = false;
				OwnerWidget->MetadataStack->Remove(this);
			}
		}
	}
}
