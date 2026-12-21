// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Inventory/Widgets/ToroInventoryWidget.h"
#include "Inventory/Widgets/ToroInventorySlotWidget.h"
#include "Inventory/InventoryBehavior.h"
#include "Inventory/ItemDefinition.h"
#include "UserInterface/Elements/CommonTextButton.h"
#include "UserInterface/UserInterfaceConfig.h"
#include "UserInterface/ToroPlayerHUD.h"
#include "Components/ComboBoxString.h"
#include "Components/PanelWidget.h"
#include "Components/TextBlock.h"
#include "CommonRichTextBlock.h"
#include "CommonButtonBase.h"
#include "Components/Image.h"
#include "GameFramework/Pawn.h"

UToroInventoryWidget::UToroInventoryWidget()
{
	bPausesGame = true;

	Filters = {
		{ TEXT("All"),			nullptr },
		{ TEXT("Equipment"),	FItemEquipmentFragment::StaticStruct() },
		{ TEXT("Notes"),		FItemTextFragment::StaticStruct() }
	};
}

bool UToroInventoryWidget::Push(const UObject* ContextObject)
{
	AToroPlayerHUD* HUD = AToroPlayerHUD::Get(ContextObject);
	if (!IsValid(HUD))
	{
		return false;
	}

	return IsValid(HUD->AddWidget(UUserInterfaceConfig::Get().GetMenuClass(StaticClass()), EToroWidgetLayer::Menu));
}

void UToroInventoryWidget::OnFilterPicked(FString, ESelectInfo::Type SelectType)
{
	if (SelectType == ESelectInfo::Direct)
	{
		return;
	}

	const int32 FilterIndex = TypeFilter->GetSelectedIndex();
	if (ActiveFilterIndex != FilterIndex && Filters.IsValidIndex(FilterIndex))
	{
		ActiveFilterIndex = FilterIndex;
		BuildEntries(Filters[ActiveFilterIndex].Value.LoadSynchronous());
	}
}

void UToroInventoryWidget::OnEntrySelected(const UToroInventorySlotWidget* InEntry)
{
	for (const TWeakObjectPtr<UToroInventorySlotWidget>& Entry : Entries)
	{
		if (Entry.IsValid())
		{
			Entry->SetIsSelected(Entry.Get() == InEntry);
		}
	}

	SelectedItem = IsValid(InEntry) ? InEntry->GetItem() : nullptr;
	UpdateContent(SelectedItem.Get());
}

void UToroInventoryWidget::OnEquipmentClicked()
{
	if (!SelectedItem.IsValid() || !Inventory.IsValid())
	{
		return;
	}

	if (Inventory->GetEquipment() == SelectedItem)
	{
		Inventory->UnequipItem();
	}
	else
	{
		Inventory->EquipItem(SelectedItem.Get());
	}

	UpdateContent(SelectedItem.Get(), false);
}

void UToroInventoryWidget::OnCloseClicked()
{
	DeactivateWidget();
}

void UToroInventoryWidget::ClearEntries()
{
	Entries.Empty();
	SlotContainer->ClearChildren();
}

void UToroInventoryWidget::BuildEntries(const UScriptStruct* Filter, const UItemDefinition* PreferredItem)
{
	ClearEntries();

	const UToroInventorySlotWidget* EntryToSelect = nullptr;
	TArray<const UItemDefinition*> Items;
	Inventory->GetItems(Items, Filter);
	for (const UItemDefinition* Item : Items)
	{
		if (!IsValid(Item))
		{
			continue;
		}

		if (UToroInventorySlotWidget* Entry = CreateWidget<UToroInventorySlotWidget>(this, SlotClass))
		{
			SlotContainer->AddChild(Entry);
			Entry->Init(Inventory.Get(), Item);

			Entry->GetOnSelected().AddUObject(this, &UToroInventoryWidget::OnEntrySelected);
			Entries.Add(Entry);

			if (!EntryToSelect || Item == PreferredItem)
			{
				EntryToSelect = Entry;
			}
		}
	}

	OnEntrySelected(EntryToSelect);
}

void UToroInventoryWidget::UpdateContent(const UItemDefinition* Item, bool bAnim)
{
	if (bAnim)
	{
		PlayAnimation(ContentAnim);
	}

	if (!IsValid(Item))
	{
		ItemNameText->SetText(FText::GetEmpty());
		ItemDescText->SetText(FText::GetEmpty());
		ItemImage->SetBrushFromTexture(nullptr);
		ItemImageWrapper->SetVisibility(ESlateVisibility::Collapsed);
		ReadContent->SetVisibility(ESlateVisibility::Collapsed);
		EquipButton->SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	ItemNameText->SetText(Item->DisplayName);
	ItemDescText->SetText(Item->Description);
	if (UTexture2D* Image = Item->Icon.LoadSynchronous())
	{
		ItemImage->SetBrushFromTexture(Image);
		ItemImageWrapper->SetVisibility(ESlateVisibility::Visible);
	}
	else
	{
		ItemImage->SetBrushFromTexture(nullptr);
		ItemImageWrapper->SetVisibility(ESlateVisibility::Collapsed);
	}

	if (const FItemTextFragment* Fragment = Item->GetFragment<FItemTextFragment>())
	{
		ReadTitleText->SetText(Fragment->Title);
		ReadTitleText->SetVisibility(Fragment->Title.IsEmptyOrWhitespace()
			? ESlateVisibility::Collapsed : ESlateVisibility::Visible
		);

		ReadBodyText->SetText(Fragment->BodyText);
		if (UTexture2D* Image = Fragment->ContentImage.LoadSynchronous())
		{
			ReadImage->SetBrushFromTexture(Image);
			ReadImageWrapper->SetVisibility(ESlateVisibility::Visible);
		}
		else
		{
			ReadImage->SetBrushFromTexture(nullptr);
			ReadImageWrapper->SetVisibility(ESlateVisibility::Collapsed);
		}

		ItemImageWrapper->SetVisibility(ESlateVisibility::Collapsed);
		ReadContent->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	}
	else
	{
		ReadContent->SetVisibility(ESlateVisibility::Collapsed);
	}

	if (Item->GetFragment<FItemEquipmentFragment>())
	{
		EquipButton->SetVisibility(ESlateVisibility::Visible);
		EquipButton->SetButtonText(Inventory->GetEquipment() == Item
			? INVTEXT("Unequip") : INVTEXT("Equip"));
	}
	else
	{
		EquipButton->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UToroInventoryWidget::NativeConstruct()
{
	Super::NativeConstruct();

	const APawn* Pawn = GetOwningPlayerPawn();
	Inventory = IsValid(Pawn) ? Pawn->GetComponentByClass<UInventoryBehavior>() : nullptr;
	if (!Inventory.IsValid())
	{
		DeactivateWidget();
		return;
	}

	ActiveFilterIndex = 0;
	TypeFilter->ClearOptions();
	TypeFilter->ClearSelection();
	for (const TPair<FString, TSoftObjectPtr<const UScriptStruct>>& Filter : Filters)
	{
		TypeFilter->AddOption(Filter.Key);
	}
	TypeFilter->SetSelectedIndex(ActiveFilterIndex);

	TypeFilter->OnSelectionChanged.RemoveAll(this);
	TypeFilter->OnSelectionChanged.AddDynamic(this, &UToroInventoryWidget::OnFilterPicked);

	EquipButton->OnClicked().RemoveAll(this);
	EquipButton->OnClicked().AddUObject(this, &UToroInventoryWidget::OnEquipmentClicked);

	CloseButton->OnClicked().RemoveAll(this);
	CloseButton->OnClicked().AddUObject(this, &UToroInventoryWidget::OnCloseClicked);

	BuildEntries(nullptr, Inventory->GetOpenItem());
}

void UToroInventoryWidget::NativeDestruct()
{
	ClearEntries();
	Super::NativeDestruct();
}
