// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Containers/Array.h"
#include "Templates/SubclassOf.h"
#include "UObject/SoftObjectPtr.h"
#include "UObject/WeakObjectPtrTemplates.h"
#include "UserInterface/Bases/ToroMenuWidget.h"
#include "ToroInventoryWidget.generated.h"

class UImage;
class UTextBlock;
class UComboBoxString;
class UPanelWidget;
class UWidgetAnimation;
class UCommonButtonBase;
class UCommonTextButton;
class UCommonRichTextBlock;
class UToroInventorySlotWidget;
class UInventoryBehavior;
class UItemDefinition;

/**
 * Blueprint base for the owning player's inventory menu.
 * Pauses gameplay while open and displays the selected item's details, readable content,
 * or equipment controls. The owning pawn supplies the inventory component.
 */
UCLASS(MinimalAPI, Abstract, Blueprintable, BlueprintType)
class UToroInventoryWidget final : public UToroMenuWidget
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UToroInventoryWidget();

	/** Pushes the configured inventory menu onto the player's HUD. Returns false if it cannot be pushed. */
	UFUNCTION(BlueprintCallable, Category = UserInterface,
		DisplayName = "Push Inventory Menu", meta = (WorldContext = ContextObject))
	static TOROSYSTEMS_API bool Push(const UObject* ContextObject);

private:

	/** Widget class used to display each inventory item. */
	UPROPERTY(EditAnywhere, Category = Settings)
	TSubclassOf<UToroInventorySlotWidget> SlotClass;

	/** Required selector for filtering items by fragment type. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UComboBoxString> TypeFilter;

	/** Required panel that holds the generated inventory slots. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UPanelWidget> SlotContainer;

	/** Required text widget for the selected item's name. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UTextBlock> ItemNameText;

	/** Required rich-text widget for the selected item's description. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UCommonRichTextBlock> ItemDescText;

	/** Required container shown when the selected item has a standalone image. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UWidget> ItemImageWrapper;

	/** Required image widget for the selected item's icon in the details panel. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UImage> ItemImage;

	/** Required container for a selected item's readable fragment. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UWidget> ReadContent;

	/** Required text widget for the readable fragment's optional title. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UTextBlock> ReadTitleText;

	/** Required rich-text widget for the readable fragment's body. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UCommonRichTextBlock> ReadBodyText;

	/** Required container shown when the readable fragment has an image. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UWidget> ReadImageWrapper;

	/** Required image widget for the readable fragment's illustration. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UImage> ReadImage;

	/** Required button that equips or unequips the selected equipment item. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UCommonTextButton> EquipButton;

	/** Required button that closes the inventory menu. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> CloseButton;

	/** Required animation played when the displayed selection changes. */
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
	void OnEquipmentClicked();
	void OnCloseClicked();

	void ClearEntries();
	void BuildEntries(const UScriptStruct* Filter, const UItemDefinition* PreferredItem = nullptr);
	void UpdateContent(const UItemDefinition* Item, bool bAnim = true);
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
};
