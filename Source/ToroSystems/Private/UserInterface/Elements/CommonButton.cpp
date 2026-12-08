// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserInterface/Elements/CommonButton.h"
#include "UserInterface/Styles/ToroButtonStyles.h"
#include "Components/ButtonSlot.h"
#include "Components/NamedSlot.h"
#include "Blueprint/WidgetTree.h"

const FName UCommonButton::ContentSlotName(TEXT("Content"));

UCommonButton::UCommonButton(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	SetStyle(UToroButtonStyleDefault::StaticClass());
}

UWidget* UCommonButton::GetContent() const
{
	return GetContentForSlot(ContentSlotName);
}

void UCommonButton::SetContent(UWidget* InContent)
{
	SetContentForSlot(ContentSlotName, InContent);
}

void UCommonButton::SetContentPadding(FMargin InPadding)
{
	ContentPadding = InPadding;
	ApplyContentProperties();
}

void UCommonButton::SetContentHorizontalAlignment(EHorizontalAlignment InAlignment)
{
	ContentHorizontalAlignment = InAlignment;
	ApplyContentProperties();
}

void UCommonButton::SetContentVerticalAlignment(EVerticalAlignment InAlignment)
{
	ContentVerticalAlignment = InAlignment;
	ApplyContentProperties();
}

void UCommonButton::ApplyContentProperties() const
{
	if (!Content)
	{
		if (UButtonSlot* ButtonSlot = Cast<UButtonSlot>(Content->Slot))
		{
			ButtonSlot->SetPadding(ContentPadding);
			ButtonSlot->SetHorizontalAlignment(ContentHorizontalAlignment);
			ButtonSlot->SetVerticalAlignment(ContentVerticalAlignment);
		}
	}
}

void UCommonButton::SynchronizeProperties()
{
	Super::SynchronizeProperties();
	ApplyContentProperties();
}

void UCommonButton::GetSlotNames(TArray<FName>& SlotNames) const
{
	Super::GetSlotNames(SlotNames);
	SlotNames.AddUnique(ContentSlotName);
}

UCommonButtonInternalBase* UCommonButton::ConstructInternalButton()
{
	Content = WidgetTree->ConstructWidget<UNamedSlot>(UNamedSlot::StaticClass(), ContentSlotName);
	Content->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	WidgetTree->RootWidget = Content;

	if (UWidget* BoundContent = GetContent())
	{
		Content->SetContent(BoundContent);
	}

	return Super::ConstructInternalButton();
}
