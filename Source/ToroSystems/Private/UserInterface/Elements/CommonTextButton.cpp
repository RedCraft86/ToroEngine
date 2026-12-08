// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserInterface/Elements/CommonTextButton.h"
#include "Components/SizeBoxSlot.h"
#include "Components/SizeBox.h"
#include "Blueprint/WidgetTree.h"
#include "CommonTextBlock.h"

UCommonTextButton::UCommonTextButton(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	if (const UCommonTextBlock* DefaultTextBlock = GetDefault<UCommonTextBlock>())
	{
		TextFont = DefaultTextBlock->GetFont();
		TextColorAndOpacity = DefaultTextBlock->GetColorAndOpacity();
		TextShadowOffset = DefaultTextBlock->GetShadowOffset();
		TextShadowColorAndOpacity = DefaultTextBlock->GetShadowColorAndOpacity();
		TextStrikeBrush = DefaultTextBlock->GetStrikeBrush();
	}
}

void UCommonTextButton::SetButtonText(const FText& InText)
{
	ButtonText = InText;
	if (TextBlock)
	{
		// Direct path since calls may be more frequent
		TextBlock->SetText(InText);
	}
}

void UCommonTextButton::SetTextAutoWrap(bool InAutoWrap)
{
	bTextAutoWrapText = InAutoWrap;
	ApplyTextProperties();
}

void UCommonTextButton::SetTextWrapAt(float InWrapAt)
{
	TextWrapTextAt = InWrapAt;
	ApplyTextProperties();
}

void UCommonTextButton::SetTextOverflowPolicy(ETextOverflowPolicy InOverflowPolicy)
{
	TextOverflowPolicy = InOverflowPolicy;
	ApplyTextProperties();
}

void UCommonTextButton::SetTextFont(const FSlateFontInfo& InFont)
{
	TextFont = InFont;
	ApplyTextProperties();
}

void UCommonTextButton::SetTextColorAndOpacity(const FSlateColor& InColorAndOpacity)
{
	TextColorAndOpacity = InColorAndOpacity;
	ApplyTextProperties();
}

void UCommonTextButton::SetTextStrikeBrush(const FSlateBrush& InStrikeBrush)
{
	TextStrikeBrush = InStrikeBrush;
	ApplyTextProperties();
}

void UCommonTextButton::SetTextShadowOffset(FVector2D InShadowOffset)
{
	TextShadowOffset = InShadowOffset;
	ApplyTextProperties();
}

void UCommonTextButton::SetTextShadowColorAndOpacity(FLinearColor InShadowColorAndOpacity)
{
	TextShadowColorAndOpacity = InShadowColorAndOpacity;
	ApplyTextProperties();
}

void UCommonTextButton::SetTextJustification(ETextJustify::Type InJustification)
{
	TextJustification = InJustification;
	ApplyTextProperties();
}

void UCommonTextButton::SetTextMargin(FMargin InMargin)
{
	TextMargin = InMargin;
	ApplyTextProperties();
}

void UCommonTextButton::SetTextLineHeightPercentage(float InLineHeightPercentage)
{
	TextLineHeightPercentage = InLineHeightPercentage;
	ApplyTextProperties();
}

void UCommonTextButton::SetTextApplyLineHeightToBottomLine(bool InApplyLineHeightToBottomLine)
{
	bTextApplyLineHeightToBottomLine = InApplyLineHeightToBottomLine;
	ApplyTextProperties();
}

void UCommonTextButton::SetTextPadding(FMargin InPadding)
{
	TextPadding = InPadding;
	ApplyTextSlotProperties();
}

void UCommonTextButton::SetTextHorizontalAlignment(EHorizontalAlignment InAlignment)
{
	TextHorizontalAlignment = InAlignment;
	ApplyTextSlotProperties();
}

void UCommonTextButton::SetTextVerticalAlignment(EVerticalAlignment InAlignment)
{
	TextVerticalAlignment = InAlignment;
	ApplyTextSlotProperties();
}

void UCommonTextButton::ApplyTextSlotProperties() const
{
	if (USizeBoxSlot* TextSlot = TextBlock ? Cast<USizeBoxSlot>(TextBlock->Slot) : nullptr)
	{
		TextSlot->SetPadding(TextPadding);
		TextSlot->SetHorizontalAlignment(TextHorizontalAlignment);
		TextSlot->SetVerticalAlignment(TextVerticalAlignment);
	}
}

void UCommonTextButton::ApplyTextProperties() const
{
	if (!TextBlock)
	{
		return;
	}

	const TSubclassOf<UCommonTextStyle> TextStyle = GetCurrentTextStyleClass();
	TextBlock->SetStyle(TextStyle);
	if (!TextStyle)
	{
		TextBlock->SetFont(TextFont);
		TextBlock->SetColorAndOpacity(TextColorAndOpacity);
		TextBlock->SetShadowOffset(TextShadowOffset);
		TextBlock->SetShadowColorAndOpacity(TextShadowColorAndOpacity);
		TextBlock->SetMargin(TextMargin);
		TextBlock->SetStrikeBrush(TextStrikeBrush);
		TextBlock->SetLineHeightPercentage(TextLineHeightPercentage);
		TextBlock->SetApplyLineHeightToBottomLine(bTextApplyLineHeightToBottomLine);
	}

	ApplyTextSlotProperties();

	TextBlock->SetText(ButtonText);
	TextBlock->SetJustification(TextJustification);
	TextBlock->SetAutoWrapText(bTextAutoWrapText);
	TextBlock->SetWrapTextAt(TextWrapTextAt);
	TextBlock->SetTextOverflowPolicy(TextOverflowPolicy);
}

void UCommonTextButton::SynchronizeProperties()
{
	Super::SynchronizeProperties();
	ApplyTextProperties();
}

void UCommonTextButton::NativeOnCurrentTextStyleChanged()
{
	Super::NativeOnCurrentTextStyleChanged();
	ApplyTextProperties();
}

UCommonButtonInternalBase* UCommonTextButton::ConstructInternalButton()
{
	USizeBox* ContentBox = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass(), TEXT("TextContainer"));
	ContentBox->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	WidgetTree->RootWidget = ContentBox;

	TextBlock = WidgetTree->ConstructWidget<UCommonTextBlock>(UCommonTextBlock::StaticClass(), TEXT("TextBlock"));
	TextBlock->SetVisibility(ESlateVisibility::HitTestInvisible);
	ContentBox->SetContent(TextBlock);
	ApplyTextProperties();

	return Super::ConstructInternalButton();
}

#if WITH_EDITOR
void UCommonTextButton::OnCreationFromPalette()
{
	Super::OnCreationFromPalette();
	SetButtonText(NSLOCTEXT("UMG", "TextBlockDefaultValue", "Text Block"));
}
#endif
