// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Inventory/Widgets/ToroInventoryWidget.h"
#include "Inventory/InventoryConfig.h"
#include "Inventory/ItemDefinition.h"
#include "Inventory/InventoryBehavior.h"
#include "Inventory/Widgets/ToroInventorySlotWidget.h"
#include "Inventory/Fragments/EquipmentItem.h"
#include "Inventory/Fragments/ReadableItem.h"
#include "UserInterface/UserInterfaceConfig.h"
#include "UserInterface/ToroPlayerHUD.h"
#include "Components/ComboBoxString.h"
#include "Components/PanelWidget.h"
#include "CommonRichTextBlock.h"
#include "CommonButtonBase.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Blueprint/WidgetTree.h"
#include "GameFramework/Pawn.h"
#include "Engine/Texture2D.h"

UToroInventoryWidget::UToroInventoryWidget()
{
	bPausesGame = true;

	Filters = {
		{ TEXT("All"),			nullptr },
		{ TEXT("Equipment"),	FEquipmentItemFragment::StaticStruct() },
		{ TEXT("Notes"),		FReadableItemFragment::StaticStruct() }
	};
}

UToroInventoryWidget* UToroInventoryWidget::Push(const UObject* ContextObject)
{
	AToroPlayerHUD* HUD = AToroPlayerHUD::Get(ContextObject);
	if (!IsValid(HUD))
	{
		return nullptr;
	}

	UClass* MenuClass = UUserInterfaceConfig::Get().MenuWidgets.Get(StaticClass());
	return Cast<UToroInventoryWidget>(HUD->AddWidget(MenuClass, EToroWidgetLayer::Menu));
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

void UToroInventoryWidget::OnCloseClicked()
{
	DeactivateWidget();
}

void UToroInventoryWidget::ClearEntries()
{
	Entries.Empty();
	SlotContainer->ClearChildren();
	DetailsContainer->ClearChildren();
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

	DetailsContainer->ClearChildren();
	if (!IsValid(Item))
	{
		ItemNameText->SetText(FText::GetEmpty());
		ItemDescText->SetText(FText::GetEmpty());
		ItemImage->SetBrushFromTexture(nullptr);
		ThumbnailContainer->SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	ItemNameText->SetText(Item->DisplayName);
	ItemDescText->SetText(Item->Description);
	if (UTexture2D* Image = Item->Icon.LoadSynchronous())
	{
		ItemImage->SetBrushFromTexture(Image);
		ThumbnailContainer->SetVisibility(ESlateVisibility::Visible);
	}
	else
	{
		ItemImage->SetBrushFromTexture(nullptr);
		ThumbnailContainer->SetVisibility(ESlateVisibility::Collapsed);
	}

	const UInventoryConfig& Config = UInventoryConfig::Get();
	for (const TInstancedStruct<FItemFragment>& Fragment : Item->Fragments)
	{
		if (!Fragment.IsValid())
		{
			continue;
		}

		if (Fragment->bHideThumbnail && ThumbnailContainer->IsVisible())
		{
			ThumbnailContainer->SetVisibility(ESlateVisibility::Collapsed);
		}

		UClass* EntryClass = Config.FragmentWidgets.Get(Fragment.Get().DetailWidget);
		if (UItemFragmentWidget* FragmentWidget = WidgetTree->ConstructWidget<UItemFragmentWidget>(EntryClass))
		{
			DetailsContainer->AddChild(FragmentWidget);
			FragmentWidget->Init(Inventory.Get(), Item);
		}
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

	CloseButton->OnClicked().RemoveAll(this);
	CloseButton->OnClicked().AddUObject(this, &UToroInventoryWidget::OnCloseClicked);

	BuildEntries(nullptr, Inventory->GetOpenItem());
}

void UToroInventoryWidget::NativeDestruct()
{
	ClearEntries();
	Super::NativeDestruct();
}
