// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "DataTypes/ToroText.h"
#include "Inventory/ItemFragment.h"
#include "Inventory/Widgets/ItemFragmentWidget.h"
// Fix: Include the definitions of the optional and soft pointer members.
#include "Misc/Optional.h"
#include "UObject/SoftObjectPtr.h"
#include "ReadableItem.generated.h"

class UTextBlock;
class UCommonTextStyle;
class UCommonWidgetCarousel;
class UCommonWidgetCarouselNavBar;
class UCommonButtonBase;
class UTexture2D;

/** Selects the content displayed on a readable page. */
UENUM(BlueprintInternalUseOnly)
enum class EReadableItemPageType : uint8
{
	Text,
	Image
};

/**
 * A single page of readable item content.
 * Choose a page type and supply the corresponding text or texture.
 */
USTRUCT(BlueprintInternalUseOnly)
struct FReadableItemPage final
{
	GENERATED_BODY()

	/** Selects which content field the page uses. */
	UPROPERTY(EditAnywhere, Category = Readable)
	EReadableItemPageType Type = EReadableItemPageType::Text;

	/** Text displayed on a text page. */
	UPROPERTY(EditAnywhere, Category = Readable, meta = (EditConditionHides,
		EditCondition = "Type == EReadableItemPageType::Text"))
	FToroText Text;

	/** Texture displayed on an image page. */
	UPROPERTY(EditAnywhere, Category = Readable, meta = (EditConditionHides,
		EditCondition = "Type == EReadableItemPageType::Image"))
	TSoftObjectPtr<UTexture2D> Image;

	/** Returns whether the text contains non-whitespace content or the image texture can be loaded synchronously. */
	bool IsValid() const;
};

/**
 * Adds an ordered set of text or image pages to an inventory item.
 * A readable item requires at least one page.
 */
USTRUCT(BlueprintInternalUseOnly, DisplayName = "Readable Item")
struct FReadableItemFragment final : public FItemFragment
{
	GENERATED_BODY()

	/** Optional heading displayed above the pages. */
	UPROPERTY(EditAnywhere, Category = Fragment)
	TOptional<FText> Title;

	/** Pages in display order. */
	UPROPERTY(EditAnywhere, Category = Fragment)
	TArray<FReadableItemPage> Pages;

	FReadableItemFragment();

#if WITH_EDITOR
	virtual bool Validate(FDataValidationContext& Context) const override;
#endif
};

/**
 * Displays a readable item's pages and navigation controls in its inventory details.
 */
UCLASS(MinimalAPI, Abstract, Blueprintable, BlueprintType)
class UReadableItemWidget final : public UItemFragmentWidget
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UReadableItemWidget();

private:

	/** Text style applied to text pages. */
	UPROPERTY(EditAnywhere, Category = Appearance)
	TSubclassOf<UCommonTextStyle> PageTextStyle;

	/** Displays the optional readable item title. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UTextBlock> TitleText;

	/** Displays and switches between the item's pages. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UCommonWidgetCarousel> PageContainer;

	/** Displays navigation for the page carousel. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UCommonWidgetCarouselNavBar> NavBar;

	/** Advances the page carousel. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> LeftButton;

	/** Moves the carousel to the previous page. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> RightButton;

	void OnLeftButton() const;
	void OnRightButton() const;
	virtual void NativeConstruct() override;
	virtual bool Init(UInventoryBehavior* InInventory, const UItemDefinition* InItem) override;
};
