// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Layout/Margin.h"
#include "Types/SlateEnums.h"
#include "CommonButtonBase.h"
#include "CommonButton.generated.h"

class UNamedSlot;

/**
 * CommonUI button that hosts a single widget in its Content slot.
 * Slot layout settings apply to the hosted widget.
 */
UCLASS(MinimalAPI, NotBlueprintable, BlueprintType, PrioritizeCategories = (Style, ContentSlot))
class UCommonButton final : public UCommonButtonBase
{
	GENERATED_BODY()

	static const FName ContentSlotName;

public:

	TOROSYSTEMS_API UCommonButton(const FObjectInitializer& ObjectInitializer);

	/** Returns the widget in the Content slot, or nullptr when the slot is empty. */
	UFUNCTION(BlueprintPure, Category = Content)
	TOROSYSTEMS_API UWidget* GetContent() const;

	/** Replaces the widget in the Content slot. Pass nullptr to clear it. */
	UFUNCTION(BlueprintCallable, Category = Content)
	TOROSYSTEMS_API void SetContent(UWidget* InContent);

	/** Returns the padding around the content. */
	UFUNCTION(BlueprintPure, Category = Content)
	FMargin GetContentPadding() const { return ContentPadding; }

	/** Sets the padding around the content. */
	UFUNCTION(BlueprintCallable, Category = Content)
	TOROSYSTEMS_API void SetContentPadding(FMargin InPadding);

	/** Returns the horizontal alignment of the content within the button. */
	UFUNCTION(BlueprintPure, Category = Content)
	EHorizontalAlignment GetContentHorizontalAlignment() const { return ContentHorizontalAlignment; }

	/** Sets the horizontal alignment of the content within the button. */
	UFUNCTION(BlueprintCallable, Category = Content)
	TOROSYSTEMS_API void SetContentHorizontalAlignment(EHorizontalAlignment InAlignment);

	/** Returns the vertical alignment of the content within the button. */
	UFUNCTION(BlueprintPure, Category = Content)
	EVerticalAlignment GetContentVerticalAlignment() const { return ContentVerticalAlignment; }

	/** Sets the vertical alignment of the content within the button. */
	UFUNCTION(BlueprintCallable, Category = Content)
	TOROSYSTEMS_API void SetContentVerticalAlignment(EVerticalAlignment InAlignment);

protected:

	/** Space between the button's edges and its content. */
	UPROPERTY(EditAnywhere, Category = ContentSlot, DisplayName = "Padding")
	FMargin ContentPadding = FMargin(4.0f, 2.0f);

	/** Horizontal placement of the content inside the padded area. */
	UPROPERTY(EditAnywhere, Category = ContentSlot, DisplayName = "Horizontal Alignment")
	TEnumAsByte<EHorizontalAlignment> ContentHorizontalAlignment = HAlign_Fill;

	/** Vertical placement of the content inside the padded area. */
	UPROPERTY(EditAnywhere, Category = ContentSlot, DisplayName = "Vertical Alignment")
	TEnumAsByte<EVerticalAlignment> ContentVerticalAlignment = VAlign_Center;

	UPROPERTY(Transient)
	TObjectPtr<UNamedSlot> Content;

	using Super::SetContentForSlot;
	using Super::GetContentForSlot;

	void ApplyContentProperties() const;

	virtual void SynchronizeProperties() override;
	virtual void GetSlotNames(TArray<FName>& SlotNames) const override;
	virtual UCommonButtonInternalBase* ConstructInternalButton() override;
};
