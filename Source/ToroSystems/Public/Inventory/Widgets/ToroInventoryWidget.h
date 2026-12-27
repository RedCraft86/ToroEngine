// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Types/SlateEnums.h"
#include "Templates/SubclassOf.h"
#include "UObject/SoftObjectPtr.h"
#include "UserInterface/Bases/ToroMenuWidget.h"
#include "ToroInventoryWidget.generated.h"

class UImage;
class UTextBlock;
class UPanelWidget;
class UComboBoxString;
class UWidgetAnimation;
class UCommonButtonBase;
class UCommonRichTextBlock;
class UToroInventorySlotWidget;
class UInventoryBehavior;
class UItemDefinition;
class UScriptStruct;

/**
 * Pausing inventory menu for the owning player's pawn.
 * Lists owned items by fragment filter and displays details for the selected item.
 */
UCLASS(MinimalAPI, Abstract, Blueprintable, BlueprintType)
class UToroInventoryWidget final : public UToroMenuWidget
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UToroInventoryWidget();

	/** Adds the configured inventory menu to the player's HUD and returns the widget added to screen. */
	UFUNCTION(BlueprintCallable, Category = UserInterface,
		DisplayName = "Push Inventory Menu", meta = (WorldContext = ContextObject))
	static TOROSYSTEMS_API UToroInventoryWidget* Push(const UObject* ContextObject);

private:

	/** Widget class used for each item in the list. */
	UPROPERTY(EditAnywhere, Category = Settings)
	TSubclassOf<UToroInventorySlotWidget> SlotClass;

	/** Lets the player narrow the list by fragment type. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UComboBoxString> TypeFilter;

	/** Holds the item slots for the active filter. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UPanelWidget> SlotContainer;

	/** Displays the selected item's name. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UTextBlock> ItemNameText;

	/** Displays the selected item's icon. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UImage> ItemImage;

	/** Holds the thumbnail and collapses when no icon is available or a fragment hides it. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UWidget> ThumbnailContainer;

	/** Displays the selected item's rich-text description. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UCommonRichTextBlock> ItemDescText;

	/** Holds the detail widgets contributed by the selected item's fragments. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UPanelWidget> DetailsContainer;

	/** Closes the inventory menu. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> CloseButton;

	/** Plays when updating the selected item's details. */
	UPROPERTY(Transient, meta = (BindWidgetAnim))
	TObjectPtr<UWidgetAnimation> ContentAnim;

	TWeakObjectPtr<UInventoryBehavior> Inventory;
	TWeakObjectPtr<const UItemDefinition> SelectedItem;
	TArray<TWeakObjectPtr<UToroInventorySlotWidget>> Entries;
	TArray<TPair<FString, TSoftObjectPtr<const UScriptStruct>>> Filters;
	int32 ActiveFilterIndex = 0;

	UFUNCTION()
	void OnFilterPicked(FString Item, ESelectInfo::Type SelectType);
	void OnEntrySelected(const UToroInventorySlotWidget* InEntry);
	void OnCloseClicked();

	void ClearEntries();
	void BuildEntries(const UScriptStruct* Filter, const UItemDefinition* PreferredItem = nullptr);
	void UpdateContent(const UItemDefinition* Item, bool bAnim = true);
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
};
