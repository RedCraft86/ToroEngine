// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "CommonButtonBase.h"
#include "Layout/Margin.h"
#include "Types/SlateEnums.h"
#include "Styling/SlateBrush.h"
#include "Styling/SlateColor.h"
#include "Styling/SlateTypes.h"
#include "Fonts/SlateFontInfo.h"
#include "Framework/Text/TextLayout.h"
#include "CommonTextButton.generated.h"

class UCommonTextBlock;

/**
 * CommonUI button with a built-in text label.
 * Appearance settings supply the label style when the button has no active text style.
 */
UCLASS(MinimalAPI, NotBlueprintable, BlueprintType, PrioritizeCategories = (Style, Text))
class UCommonTextButton final : public UCommonButtonBase
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UCommonTextButton(const FObjectInitializer& ObjectInitializer);

	/** Returns the button's label text. */
	UFUNCTION(BlueprintPure, Category = "Text")
	const FText& GetButtonText() const { return ButtonText; }

	/** Sets the button's label text. */
	UFUNCTION(BlueprintCallable, Category = "Text", meta = (AutoCreateRefTerm = "InText"))
	TOROSYSTEMS_API void SetButtonText(const FText& InText);

	/** Returns automatic wrapping to the available width. */
	UFUNCTION(BlueprintPure, Category = "Text|Wrapping")
	bool GetTextAutoWrap() const { return bTextAutoWrapText; }

	/** Sets automatic wrapping to the available width. */
	UFUNCTION(BlueprintCallable, Category = "Text|Wrapping")
	TOROSYSTEMS_API void SetTextAutoWrap(bool InAutoWrap);

	/** Returns the fixed wrapping width in Slate units. Zero disables fixed-width wrapping. */
	UFUNCTION(BlueprintPure, Category = "Text|Wrapping")
	float GetTextWrapAt() const { return TextWrapTextAt; }

	/** Sets the fixed wrapping width in Slate units. Zero disables fixed-width wrapping. */
	UFUNCTION(BlueprintCallable, Category = "Text|Wrapping")
	TOROSYSTEMS_API void SetTextWrapAt(float InWrapAt);

	/** Returns how the label displays overflowing text. */
	UFUNCTION(BlueprintPure, Category = "Text")
	ETextOverflowPolicy GetTextOverflowPolicy() const { return TextOverflowPolicy; }

	/** Sets how the label displays overflowing text. */
	UFUNCTION(BlueprintCallable, Category = "Text")
	TOROSYSTEMS_API void SetTextOverflowPolicy(ETextOverflowPolicy InOverflowPolicy);

	/** Returns the fallback font. */
	UFUNCTION(BlueprintPure, Category = "Text|Appearance")
	const FSlateFontInfo& GetTextFont() const { return TextFont; }

	/** Sets the fallback font. */
	UFUNCTION(BlueprintCallable, Category = "Text|Appearance")
	TOROSYSTEMS_API void SetTextFont(const FSlateFontInfo& InFont);

	/** Returns the fallback label tint and opacity. */
	UFUNCTION(BlueprintPure, Category = "Text|Appearance")
	const FSlateColor& GetTextColorAndOpacity() const { return TextColorAndOpacity; }

	/** Sets the fallback label tint and opacity. */
	UFUNCTION(BlueprintCallable, Category = "Text|Appearance")
	TOROSYSTEMS_API void SetTextColorAndOpacity(const FSlateColor& InColorAndOpacity);

	/** Returns the fallback strikethrough brush. */
	UFUNCTION(BlueprintPure, Category = "Text|Appearance")
	const FSlateBrush& GetTextStrikeBrush() const { return TextStrikeBrush; }

	/** Sets the fallback strikethrough brush. */
	UFUNCTION(BlueprintCallable, Category = "Text|Appearance")
	TOROSYSTEMS_API void SetTextStrikeBrush(const FSlateBrush& InStrikeBrush);

	/** Returns the fallback shadow offset in Slate units. */
	UFUNCTION(BlueprintPure, Category = "Text|Shadow")
	FVector2D GetTextShadowOffset() const { return TextShadowOffset; }

	/** Sets the fallback shadow offset in Slate units. */
	UFUNCTION(BlueprintCallable, Category = "Text|Shadow")
	TOROSYSTEMS_API void SetTextShadowOffset(FVector2D InShadowOffset);

	/** Returns the fallback shadow tint and opacity. */
	UFUNCTION(BlueprintPure, Category = "Text|Shadow")
	FLinearColor GetTextShadowColorAndOpacity() const { return TextShadowColorAndOpacity; }

	/** Sets the fallback shadow tint and opacity. */
	UFUNCTION(BlueprintCallable, Category = "Text|Shadow")
	TOROSYSTEMS_API void SetTextShadowColorAndOpacity(FLinearColor InShadowColorAndOpacity);

	/** Returns the alignment of lines within the label. */
	UFUNCTION(BlueprintPure, Category = "Text|Layout")
	ETextJustify::Type GetTextJustification() const { return TextJustification; }

	/** Sets the alignment of lines within the label. */
	UFUNCTION(BlueprintCallable, Category = "Text|Layout")
	TOROSYSTEMS_API void SetTextJustification(ETextJustify::Type InJustification);

	/** Returns the fallback margin inside the label. */
	UFUNCTION(BlueprintPure, Category = "Text|Layout")
	FMargin GetTextMargin() const { return TextMargin; }

	/** Sets the fallback margin inside the label. */
	UFUNCTION(BlueprintCallable, Category = "Text|Layout")
	TOROSYSTEMS_API void SetTextMargin(FMargin InMargin);

	/** Returns the fallback line-height multiplier. */
	UFUNCTION(BlueprintPure, Category = "Text|Layout")
	float GetTextLineHeightPercentage() const { return TextLineHeightPercentage; }

	/** Sets the fallback line-height multiplier. */
	UFUNCTION(BlueprintCallable, Category = "Text|Layout")
	TOROSYSTEMS_API void SetTextLineHeightPercentage(float InLineHeightPercentage);

	/** Returns whether the fallback line-height multiplier applies to the final line. */
	UFUNCTION(BlueprintPure, Category = "Text|Layout")
	bool GetTextApplyLineHeightToBottomLine() const { return bTextApplyLineHeightToBottomLine; }

	/** Sets whether the fallback line-height multiplier applies to the final line. */
	UFUNCTION(BlueprintCallable, Category = "Text|Layout")
	TOROSYSTEMS_API void SetTextApplyLineHeightToBottomLine(bool InApplyLineHeightToBottomLine);

	/** Returns the padding around the label. */
	UFUNCTION(BlueprintPure, Category = "Text|Slot")
	FMargin GetTextPadding() const { return TextPadding; }

	/** Sets the padding around the label. */
	UFUNCTION(BlueprintCallable, Category = "Text|Slot")
	TOROSYSTEMS_API void SetTextPadding(FMargin InPadding);

	/** Returns the label's horizontal alignment within the button. */
	UFUNCTION(BlueprintPure, Category = "Text|Slot")
	EHorizontalAlignment GetTextHorizontalAlignment() const { return TextHorizontalAlignment; }

	/** Sets the label's horizontal alignment within the button. */
	UFUNCTION(BlueprintCallable, Category = "Text|Slot")
	TOROSYSTEMS_API void SetTextHorizontalAlignment(EHorizontalAlignment InAlignment);

	/** Returns the label's vertical alignment within the button. */
	UFUNCTION(BlueprintPure, Category = "Text|Slot")
	EVerticalAlignment GetTextVerticalAlignment() const { return TextVerticalAlignment; }

	/** Sets the label's vertical alignment within the button. */
	UFUNCTION(BlueprintCallable, Category = "Text|Slot")
	TOROSYSTEMS_API void SetTextVerticalAlignment(EVerticalAlignment InAlignment);

private:

	/** Label displayed by the button. */
	UPROPERTY(EditAnywhere, Category = "Text")
	FText ButtonText;

	/** Wraps the label to the available width. */
	UPROPERTY(EditAnywhere, Category = "Text|Wrapping", DisplayName = "Auto Wrap")
	bool bTextAutoWrapText = false;

	/** Fixed wrapping width in Slate units. Zero disables fixed-width wrapping. */
	UPROPERTY(EditAnywhere, Category = "Text|Wrapping", DisplayName = "Wrap At", meta = (ClampMin = 0.0f, UIMin = 0.0f))
	float TextWrapTextAt = 0.0f;

	/** Controls how the label displays text that exceeds the available width. */
	UPROPERTY(EditAnywhere, Category = "Text", DisplayName = "Overflow Policy")
	ETextOverflowPolicy TextOverflowPolicy = ETextOverflowPolicy::Clip;

	/** Font used when the button supplies no text style. */
	UPROPERTY(EditAnywhere, Category = "Text|Appearance", DisplayName = "Font")
	FSlateFontInfo TextFont;

	/** Tint and opacity of the label when using the fallback style. */
	UPROPERTY(EditAnywhere, Category = "Text|Appearance", DisplayName = "Color and Opacity")
	FSlateColor TextColorAndOpacity;

	/** Brush for the label's strikethrough when using the fallback style. */
	UPROPERTY(EditAnywhere, Category = "Text|Appearance", DisplayName = "Strike Brush")
	FSlateBrush TextStrikeBrush;

	/** Offset of the label shadow in Slate units when using the fallback style. */
	UPROPERTY(EditAnywhere, Category = "Text|Shadow", DisplayName = "Shadow Offset")
	FVector2D TextShadowOffset;

	/** Tint and opacity of the label shadow when using the fallback style. */
	UPROPERTY(EditAnywhere, Category = "Text|Shadow", DisplayName = "Shadow Color and Opacity")
	FLinearColor TextShadowColorAndOpacity;

	/** Alignment of lines within the label. */
	UPROPERTY(EditAnywhere, Category = "Text|Layout", DisplayName = "Justification")
	TEnumAsByte<ETextJustify::Type> TextJustification = ETextJustify::Center;

	/** Space around the text inside the label when using the fallback style. */
	UPROPERTY(EditAnywhere, Category = "Text|Layout", DisplayName = "Margin")
	FMargin TextMargin = FMargin(0.0f);

	/** Line-height multiplier when using the fallback style. A value of 1 uses the font's normal line height. */
	UPROPERTY(EditAnywhere, Category = "Text|Layout", DisplayName = "Line Height Percentage")
	float TextLineHeightPercentage = 1.0f;

	/** Applies the fallback line-height multiplier to the final line as well. */
	UPROPERTY(EditAnywhere, Category = "Text|Layout", DisplayName = "Apply Line Height to Bottom Line")
	bool bTextApplyLineHeightToBottomLine = true;

	/** Space between the button's edges and the label. */
	UPROPERTY(EditAnywhere, Category = "Text|Slot", DisplayName = "Padding")
	FMargin TextPadding = FMargin(4.0f, 2.0f);

	/** Horizontal placement of the label inside the padded area. */
	UPROPERTY(EditAnywhere, Category = "Text|Slot", DisplayName = "Horizontal Alignment")
	TEnumAsByte<EHorizontalAlignment> TextHorizontalAlignment = HAlign_Fill;

	/** Vertical placement of the label inside the padded area. */
	UPROPERTY(EditAnywhere, Category = "Text|Slot", DisplayName = "Vertical Alignment")
	TEnumAsByte<EVerticalAlignment> TextVerticalAlignment = VAlign_Center;

	UPROPERTY(Transient)
	TObjectPtr<UCommonTextBlock> TextBlock;

	void ApplyTextProperties() const;
	void ApplyTextSlotProperties() const;

	virtual void SynchronizeProperties() override;
	virtual void NativeOnCurrentTextStyleChanged() override;
	virtual UCommonButtonInternalBase* ConstructInternalButton() override;

#if WITH_EDITOR
	virtual void OnCreationFromPalette() override;
#endif
};
