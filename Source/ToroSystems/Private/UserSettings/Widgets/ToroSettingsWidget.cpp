// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserSettings/Widgets/ToroSettingsWidget.h"
#include "UserSettings/Widgets/Rows/ToroSettingHeaderRow.h"
#include "UserSettings/Widgets/Rows/ToroSettingActionRow.h"
#include "UserSettings/Widgets/Rows/ToroSettingSliderRow.h"
#include "UserSettings/Widgets/Rows/ToroSettingPickerRow.h"
#include "UserSettings/Widgets/Rows/ToroSettingRowWidget.h"
#include "UserSettings/Registration/UserSettingsRegistry.h"
#include "UserSettings/Registration/UserSettingsBuilder.h"
#include "UserSettings/UserSettingsManager.h"
#include "UserInterface/Elements/CommonTextButton.h"
#include "UserInterface/UserInterfaceConfig.h"
#include "UserInterface/ToroPlayerHUD.h"
#include "Utilities/ToroLogging.h"
#include "CommonAnimatedSwitcher.h"
#include "Blueprint/WidgetTree.h"
#include "Components/VerticalBox.h"
#include "Components/ExpandableArea.h"
#include "Components/ScrollBox.h"
#include "Components/TextBlock.h"

#define LOCTEXT_NAMESPACE "UserSettings"

UToroSettingsWidget::UToroSettingsWidget()
	: TabPadding(2.0f, 4.0f, 2.0f, 4.0f)
	, Registry(MakeUnique<FUserSettingsRegistry>())
	, MetadataStack(TArrayAccumulator<FUserSettingMetadata>::Make())
{
	bPausesGame = true;
	MetadataStack->OnChanged().AddUObject(this, &UToroSettingsWidget::OnMetadataChanged);
}

UToroSettingsWidget* UToroSettingsWidget::Push(const UObject* ContextObject)
{
	AToroPlayerHUD* HUD = AToroPlayerHUD::Get(ContextObject);
	if (!IsValid(HUD))
	{
		return nullptr;
	}

	const TSubclassOf<UUserWidget> WidgetClass = UUserInterfaceConfig::Get().MenuWidgets.Get(StaticClass());
	return Cast<UToroSettingsWidget>(HUD->AddWidget(WidgetClass.Get(), EToroWidgetLayer::Menu));
}

void UToroSettingsWidget::ClearRows()
{
	for (const TWeakObjectPtr<UToroSettingRowWidget>& Row : SettingRows)
	{
		if (Row.IsValid())
		{
			Row->Reset();
		}
	}
	SettingRows.Reset();
}

void UToroSettingsWidget::BuildMenu()
{
	TabButtons.Empty();
	TabContainer->ClearChildren();
	PageContainer->ClearChildren();
	if (!UserSettings.IsValid())
	{
		return;
	}

	int32 ButtonIdx = 0;
	TSet<FName> MissingRowClasses;
	for (int32 i = 0; i < Registry->Num(); i++)
	{
		const FUserSettingPage* Page = (*Registry)[i];
		if (!Page)
		{
			continue;
		}

		UWidget* PageWidget = AddPage(Page, MissingRowClasses);
		if (!PageWidget)
		{
			continue;
		}

		PageContainer->AddChild(PageWidget);

		UCommonTextButton* TabButton = WidgetTree->ConstructWidget<UCommonTextButton>();
		TabButton->OnClicked().AddUObject(this, &UToroSettingsWidget::OnTabClicked, ButtonIdx);
		TabButton->SetButtonText(Page->GetMetadata().DisplayName);
		TabButton->SetIsInteractableWhenSelected(false);
		TabButton->SetIsSelectable(true);
		TabButton->SetStyle(TabStyle);
		TabButton->SetPadding(TabPadding);
		TabContainer->AddChild(TabButton);
		TabButtons.Add(TabButton);

		ButtonIdx++;
	}

	for (const FName Property : MissingRowClasses)
	{
		TORO_LOG(Warning, TEXT("%s: Assign %s to display the corresponding settings rows."),
			*GetClass()->GetPathName(), *Property.ToString());
	}
}

UWidget* UToroSettingsWidget::AddPage(const FUserSettingPage* Page, TSet<FName>& MissingRowClasses)
{
	if (!Page)
	{
		return nullptr;
	}

	UScrollBox* Scroll = WidgetTree->ConstructWidget<UScrollBox>();
	for (int32 i = 0; i < Page->Num(); i++)
	{
		if (UWidget* Section = AddSection((*Page)[i], MissingRowClasses))
		{
			Scroll->AddChild(Section);
		}
	}

	Scroll->SetAlwaysShowScrollbar(true);
	Scroll->SetAlwaysShowScrollbarTrack(true);
	return Scroll;
}

UWidget* UToroSettingsWidget::AddSection(const FUserSettingSection* Section, TSet<FName>& MissingRowClasses)
{
	if (!Section)
	{
		return nullptr;
	}

	FSlateBrush EmptyBrush;
	EmptyBrush.DrawAs = ESlateBrushDrawType::NoDrawType;

	UExpandableArea* Area = WidgetTree->ConstructWidget<UExpandableArea>();
	Area->SetClipping(EWidgetClipping::ClipToBounds);
	Area->SetBorderBrush(EmptyBrush);
	Area->SetStyle(SectionAreaStyle);

	if (!HeaderRowClass)
	{
		MissingRowClasses.Add(GET_MEMBER_NAME_CHECKED(UToroSettingsWidget, HeaderRowClass));
	}
	else if (UToroSettingHeaderRow* Header = CreateWidget<UToroSettingHeaderRow>(this, HeaderRowClass))
	{
		Header->Init(this, Section->GetMetadata());
		Area->SetContentForSlot(TEXT("Header"), Header);
	}

	UVerticalBox* Rows = WidgetTree->ConstructWidget<UVerticalBox>();
	for (int32 i = 0; i < Section->Num(); i++)
	{
		if (UWidget* Row = AddEntry((*Section)[i], MissingRowClasses))
		{
			Rows->AddChildToVerticalBox(Row);
		}
	}

	Area->SetContentForSlot(TEXT("Body"), Rows);
	Area->SetIsExpanded(true);
	return Area;
}

UWidget* UToroSettingsWidget::AddEntry(const FUserSettingEntry* Entry, TSet<FName>& MissingRowClasses)
{
	if (!Entry)
	{
		return nullptr;
	}

	switch (Entry->GetMetadata().Type)
	{
	case EUserSettingEntryType::Action:
		if (!ActionRowClass)
		{
			MissingRowClasses.Add(GET_MEMBER_NAME_CHECKED(UToroSettingsWidget, ActionRowClass));
			return nullptr;
		}
		if (UToroSettingActionRow* Row = CreateWidget<UToroSettingActionRow>(this, ActionRowClass))
		{
			Row->Init(this, Entry);
			return Row;
		}
		return nullptr;

	case EUserSettingEntryType::Slider:
		if (!SliderRowClass)
		{
			MissingRowClasses.Add(GET_MEMBER_NAME_CHECKED(UToroSettingsWidget, SliderRowClass));
			return nullptr;
		}
		if (UToroSettingSliderRow* Row = CreateWidget<UToroSettingSliderRow>(this, SliderRowClass))
		{
			Row->Init(this, Entry);
			return Row;
		}
		return nullptr;

	case EUserSettingEntryType::Picker:
		if (!PickerRowClass)
		{
			MissingRowClasses.Add(GET_MEMBER_NAME_CHECKED(UToroSettingsWidget, PickerRowClass));
			return nullptr;
		}
		if (UToroSettingPickerRow* Row = CreateWidget<UToroSettingPickerRow>(this, PickerRowClass))
		{
			Row->Init(this, Entry);
			return Row;
		}
		return nullptr;

	default:
		return nullptr;
	}
}

void UToroSettingsWidget::OnCloseClicked()
{
	if (UserSettings.IsValid())
	{
		UserSettings->ApplySettings(false);
	}

	DeactivateWidget();
}

void UToroSettingsWidget::OnTabClicked(int32 Index) const
{
	if (TabButtons.IsValidIndex(Index) && Index < PageContainer->GetChildrenCount())
	{
		PageContainer->SetActiveWidgetIndex(Index);
		for (int32 i = 0; i < TabButtons.Num(); i++)
		{
			if (i == Index)
			{
				TabButtons[i]->SetIsSelected(true, false);
			}
			else
			{
				TabButtons[i]->ClearSelection();
			}
		}
	}
}

void UToroSettingsWidget::OnPageChanged(UWidget*, int32) const
{
	OnMetadataChanged();
}

void UToroSettingsWidget::OnMetadataChanged() const
{
	FUserSettingMetadata Metadata;
	if (const FUserSettingMetadata* MetadataPtr = MetadataStack->GetLast())
	{
		Metadata = *MetadataPtr;
	}
	else if (const FUserSettingPage* Page = (*Registry)[PageContainer->GetActiveWidgetIndex()])
	{
		Metadata = Page->GetMetadata();
	}

	MetaLabelText->SetText(Metadata.DisplayName);
	MetaDescText->SetText(Metadata.Description);
	MetaImpactText->SetText(EUserSettingImpact::ToDisplayText(Metadata.Impact));
	MetaImpactText->SetColorAndOpacity(Metadata.GetImpactColor());
}

bool UToroSettingsWidget::NativeOnHandleBackAction()
{
	if (UserSettings.IsValid())
	{
		UserSettings->ApplySettings(false);
	}

	return Super::NativeOnHandleBackAction();
}

void UToroSettingsWidget::NativeConstruct()
{
	Super::NativeConstruct();

	CloseButton->OnClicked().RemoveAll(this);
	CloseButton->OnClicked().AddUObject(this, &UToroSettingsWidget::OnCloseClicked);

	PageContainer->OnActiveWidgetIndexChanged.RemoveAll(this);
	PageContainer->OnActiveWidgetIndexChanged.AddUObject(this, &UToroSettingsWidget::OnPageChanged);

	ClearRows();
	Registry->Reset();
	UserSettings = UUserSettingsManager::Get();
	if (UserSettings.IsValid())
	{
		UUserSettingsBuilder::Build(*Registry, UserSettings.Get());
	}

	BuildMenu();
	if (!TabButtons.IsEmpty())
	{
		PageContainer->SetDisableTransitionAnimation(true);
		OnTabClicked(0);
		PageContainer->SetDisableTransitionAnimation(false);
	}

	OnMetadataChanged();
}

void UToroSettingsWidget::NativeDestruct()
{
	ClearRows();
	Super::NativeDestruct();
}

#undef LOCTEXT_NAMESPACE
