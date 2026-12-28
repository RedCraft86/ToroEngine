// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserInterface/Widgets/ToroNoticeWidget.h"
#include "UserInterface/Elements/AnimatedWidgetList.h"
#include "UserInterface/Styles/ToroBorderStyles.h"
#include "UserInterface/Styles/ToroTextStyles.h"
#include "UserInterface/UserInterfaceConfig.h"
#include "UserInterface/ToroPlayerHUD.h"
#include "Components/BorderSlot.h"
#include "Components/SizeBoxSlot.h"
#include "Components/SizeBox.h"
#include "Blueprint/WidgetTree.h"
#include "CommonTextBlock.h"
#include "CommonBorder.h"

UToroNoticeWidget::UToroNoticeWidget()
	: TextStyle(UToroTextStyleHud::StaticClass())
	, BorderStyle(UToroBorderStyleTextShadow::StaticClass())
	, TextBorderPadding(15.0f, 15.0f)
{
	AutoLayer = EToroWidgetLayer::Overlay;
}

bool UToroNoticeWidget::AddNotice(const UObject* ContextObject, const FText& Text,
	float ExtraTime, bool bAllowConsecutiveDuplicates)
{
	const AToroPlayerHUD* HUD = AToroPlayerHUD::Get(ContextObject);
	if (UToroNoticeWidget* Widget = HUD ? HUD->GetAutoWidget<UToroNoticeWidget>() : nullptr)
	{
		return Widget->AddInternal(Text, ExtraTime, bAllowConsecutiveDuplicates);
	}
	return false;
}

void UToroNoticeWidget::ClearNotices(const UObject* ContextObject)
{
	const AToroPlayerHUD* HUD = AToroPlayerHUD::Get(ContextObject);
	if (UToroNoticeWidget* Widget = HUD ? HUD->GetAutoWidget<UToroNoticeWidget>() : nullptr)
	{
		Widget->ClearAllInternal();
	}
}

FGuid UToroNoticeWidget::CreateTextEntry(const FText& Text) const
{
	UCommonBorder* Border = WidgetTree->ConstructWidget<UCommonBorder>();
	Border->SetStyle(BorderStyle);

	UCommonTextBlock* TextBlock = WidgetTree->ConstructWidget<UCommonTextBlock>();
	TextBlock->SetJustification(ETextJustify::Center);
	TextBlock->SetStyle(TextStyle);
	TextBlock->SetText(Text);

	UBorderSlot* BorderSlot = CastChecked<UBorderSlot>(Border->AddChild(TextBlock));
	BorderSlot->SetHorizontalAlignment(HAlign_Center);
	BorderSlot->SetVerticalAlignment(VAlign_Fill);
	BorderSlot->SetPadding(TextBorderPadding);

	const FGuid EntryId = NoticeList->AddEntry(Border, true);
	if (const USizeBox* Wrapper = Cast<USizeBox>(NoticeList->GetEntryWidget(EntryId, true)))
	{
		if (USizeBoxSlot* WrapperSlot = Cast<USizeBoxSlot>(Wrapper->GetContentSlot()))
		{
			WrapperSlot->SetHorizontalAlignment(HAlign_Center);
		}
	}

	return EntryId;
}

bool UToroNoticeWidget::AddInternal(const FText& Text, float ExtraTime, bool bAllowConsecutiveDuplicates)
{
	if (Text.IsEmptyOrWhitespace())
	{
		return false;
	}

	const FString TextStr = Text.ToString();
	if (Entries.IsEmpty() || bAllowConsecutiveDuplicates || Entries.Last().NoticeStr != TextStr)
	{
		FEntry Entry;
		Entry.NoticeStr = TextStr;
		Entry.EntryId = CreateTextEntry(Text);
		Entry.Lifetime = UUserInterfaceConfig::Get().CalcReadingTime(Text, ExtraTime);

		if (Entry.EntryId.IsValid())
		{
			Entries.Add(Entry);
			return true;
		}
	}

	return false;
}

void UToroNoticeWidget::ClearAllInternal()
{
	for (FEntry& Entry : Entries)
	{
		Entry.Lifetime = 0.0f;
	}
}

void UToroNoticeWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	if (Entries.IsEmpty())
	{
		return;
	}

	for (auto It = Entries.CreateIterator(); It; ++It)
	{
		if ((It->Lifetime -= InDeltaTime) <= 0.0f)
		{
			NoticeList->RemoveEntry(It->EntryId);
			It.RemoveCurrent();
		}
	}
}
