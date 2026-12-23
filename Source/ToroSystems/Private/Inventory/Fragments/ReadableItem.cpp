// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Inventory/Fragments/ReadableItem.h"
#include "Inventory/ItemDefinition.h"
#include "UserInterface/Elements/ToroRichTextBlock.h"
#include "UserInterface/Styles/ToroTextStyles.h"
#include "CommonWidgetCarouselNavBar.h"
#include "CommonWidgetCarousel.h"
#include "CommonButtonBase.h"
#include "Blueprint/WidgetTree.h"
#include "Components/TextBlock.h"
#include "Components/ScaleBox.h"
#include "Components/Image.h"
// Fix: Include the texture definition where image pages are loaded.
#include "Engine/Texture2D.h"
#if WITH_EDITOR
#include "Misc/DataValidation.h"
#endif

bool FReadableItemPage::IsValid() const
{
	return Type == EReadableItemPageType::Text
		? !(*Text).IsEmptyOrWhitespace()
		: Image.LoadSynchronous() != nullptr;
}

FReadableItemFragment::FReadableItemFragment()
{
	PriorityOffset = +2;
	bHideThumbnail = true;
	DetailWidget = UReadableItemWidget::StaticClass();
}

#if WITH_EDITOR
bool FReadableItemFragment::Validate(FDataValidationContext& Context) const
{
	bool bValid = true;
	if (Pages.IsEmpty())
	{
		Context.AddError(INVTEXT("Readable has no pages to display."));
		bValid = false;
	}
	for (int32 i = 0; i < Pages.Num(); i++)
	{
		if (!Pages[i].IsValid())
		{
			Context.AddError(FText::Format(INVTEXT("Readable page at [{0}] has invalid content."), i));
			bValid = false;
		}
	}
	return bValid;
}
#endif

UReadableItemWidget::UReadableItemWidget()
{
	PageTextStyle = UToroTextStyleBody::StaticClass();
}

void UReadableItemWidget::OnLeftButton() const
{
	PageContainer->NextPage();
}

void UReadableItemWidget::OnRightButton() const
{
	PageContainer->PreviousPage();
}

void UReadableItemWidget::NativeConstruct()
{
	Super::NativeConstruct();

	NavBar->SetLinkedCarousel(PageContainer);

	LeftButton->OnClicked().RemoveAll(this);
	LeftButton->OnClicked().AddUObject(this, &UReadableItemWidget::OnLeftButton);

	RightButton->OnClicked().RemoveAll(this);
	RightButton->OnClicked().AddUObject(this, &UReadableItemWidget::OnRightButton);
}

bool UReadableItemWidget::Init(UInventoryBehavior* InInventory, const UItemDefinition* InItem)
{
	if (!Super::Init(InInventory, InItem))
	{
		return false;
	}

	const FReadableItemFragment* Readable = InItem->GetFragment<FReadableItemFragment>();
	if (!Readable)
	{
		RemoveFromParent();
		return false;
	}

	if (Readable->Title.IsSet())
	{
		TitleText->SetText(Readable->Title.GetValue());
	}
	else
	{
		TitleText->SetVisibility(ESlateVisibility::Collapsed);
	}

	PageContainer->ClearChildren();
	for (const FReadableItemPage& Page : Readable->Pages)
	{
		if (Page.Type == EReadableItemPageType::Text)
		{
			UToroRichTextBlock* TextWidget = WidgetTree->ConstructWidget<UToroRichTextBlock>();
			TextWidget->SetStyle(PageTextStyle);
			TextWidget->SetText(Page.Text);
			PageContainer->AddChild(TextWidget);
		}
		else
		{
			UImage* ImageWidget = WidgetTree->ConstructWidget<UImage>();
			ImageWidget->SetBrushFromTexture(Page.Image.LoadSynchronous());

			UScaleBox* ImageWrapper = WidgetTree->ConstructWidget<UScaleBox>();
			ImageWrapper->SetContent(ImageWidget);

			PageContainer->AddChild(ImageWrapper);
		}
	}

	const bool bHasMultiplePages = Readable->Pages.Num() > 1;
	LeftButton->SetIsEnabled(bHasMultiplePages);
	RightButton->SetIsEnabled(bHasMultiplePages);

	return true;
}
