// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserInterface/Widgets/ToroCaptionWidget.h"
#include "UserInterface/Elements/AnimatedWidgetList.h"
#include "UserInterface/Elements/ToroRichTextBlock.h"
#include "UserInterface/Styles/ToroBorderStyles.h"
#include "UserInterface/Styles/ToroTextStyles.h"
#include "UserInterface/UserInterfaceConfig.h"
#include "UserInterface/ToroPlayerHUD.h"
#include "Character/CharacterDatabase.h"
#include "Components/BorderSlot.h"
#include "Components/SizeBoxSlot.h"
#include "Components/SizeBox.h"
#include "Blueprint/WidgetTree.h"
#include "CommonBorder.h"

bool FToroCaptionData::IsValid() const
{
	return !Content.IsEmptyOrWhitespace();
}

FText FToroCaptionData::CreateLine(const UObject* Context) const
{
	const bool bHasSpeaker = Speaker.IsValid();
	FText SpeakerName = FText::GetEmpty();
	if (bHasSpeaker)
	{
		if (const FToroCharacterEntry* Char = FToroCharacterEntry::Get(Context, Speaker))
		{
			SpeakerName = Char->DisplayName;
		}

		if (SpeakerName.IsEmptyOrWhitespace())
		{
			SpeakerName = FText::FromString(
				FName::NameToDisplayString(Speaker.GetTagLeafName().ToString(), false)
			);
		}
	}

	switch (Type)
	{
	case EToroCaptionType::Spoken:
		return bHasSpeaker
			? FText::Format(INVTEXT("{0}: {1}"), SpeakerName, Content)
			: Content;

	case EToroCaptionType::Thought:
		return bHasSpeaker
			? FText::Format(INVTEXT("({0}: {1})"), SpeakerName, Content)
			: FText::Format(INVTEXT("({0})"), Content);
	}

	return INVTEXT("[Unknown Caption Line]");
}

UToroCaptionWidget::UToroCaptionWidget()
	: TextStyle(UToroTextStyleHud::StaticClass())
	, BorderStyle(UToroBorderStyleHud::StaticClass())
	, TextBorderPadding(2.0f, 2.0f)
{
	AutoLayer = EToroWidgetLayer::Overlay;
}

bool UToroCaptionWidget::AddCaption(const UObject* ContextObject,
	const FToroCaptionData& Data, float ExtraTime, bool bExtendTime)
{
	const AToroPlayerHUD* HUD = AToroPlayerHUD::Get(ContextObject);
	if (UToroCaptionWidget* Widget = HUD ? HUD->GetAutoWidget<UToroCaptionWidget>() : nullptr)
	{
		return Widget->AddInternal(Data, ExtraTime, bExtendTime);
	}
	return false;
}

void UToroCaptionWidget::ClearCaptions(const UObject* ContextObject)
{
	const AToroPlayerHUD* HUD = AToroPlayerHUD::Get(ContextObject);
	if (UToroCaptionWidget* Widget = HUD ? HUD->GetAutoWidget<UToroCaptionWidget>() : nullptr)
	{
		Widget->ClearAllInternal();
	}
}

FGuid UToroCaptionWidget::CreateTextEntry(const FText& Text) const
{
	UCommonBorder* Border = WidgetTree->ConstructWidget<UCommonBorder>();
	Border->SetStyle(BorderStyle);

	UToroRichTextBlock* TextBlock = WidgetTree->ConstructWidget<UToroRichTextBlock>();
	TextBlock->SetJustification(ETextJustify::Center);
	TextBlock->SetStyle(TextStyle);
	TextBlock->SetText(Text);

	UBorderSlot* BorderSlot = CastChecked<UBorderSlot>(Border->AddChild(TextBlock));
	BorderSlot->SetHorizontalAlignment(HAlign_Center);
	BorderSlot->SetVerticalAlignment(VAlign_Fill);
	BorderSlot->SetPadding(TextBorderPadding);

	const FGuid EntryId = CaptionList->AddEntry(Border, true);
	if (const USizeBox* Wrapper = Cast<USizeBox>(CaptionList->GetEntryWidget(EntryId, true)))
	{
		if (USizeBoxSlot* WrapperSlot = Cast<USizeBoxSlot>(Wrapper->GetContentSlot()))
		{
			WrapperSlot->SetHorizontalAlignment(HAlign_Center);
		}
	}

	return EntryId;
}

bool UToroCaptionWidget::AddInternal(const FToroCaptionData& Data, float ExtraTime, bool bExtendTime)
{
	if (!Data.IsValid())
	{
		return false;
	}

	float AdditionalTime = ExtraTime;
	if (bExtendTime)
	{
		for (const FEntry& Entry : Entries)
		{
			AdditionalTime += Entry.Lifetime * 0.5f;
		}
	}

	FEntry Entry;
	Entry.CaptionText = Data.CreateLine(this);
	Entry.EntryId = CreateTextEntry(Entry.CaptionText);
	Entry.Lifetime = UUserInterfaceConfig::Get().CalcReadingTime(Entry.CaptionText, AdditionalTime);

	if (Entry.EntryId.IsValid())
	{
		Entries.Add(Entry);
		return true;
	}

	return false;
}

void UToroCaptionWidget::ClearAllInternal()
{
	for (FEntry& Entry : Entries)
	{
		Entry.Lifetime = 0.0f;
	}
}

void UToroCaptionWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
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
			CaptionList->RemoveEntry(It->EntryId);
			It.RemoveCurrent();
		}
	}
}
