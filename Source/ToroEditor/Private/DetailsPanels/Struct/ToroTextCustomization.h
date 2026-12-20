// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "DetailWidgetRow.h"
#include "Input/Reply.h"
#include "Layout/Children.h"
#include "Styling/AppStyle.h"
#include "UObject/StrongObjectPtr.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/WeakObjectPtrTemplates.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SWidgetSwitcher.h"
#include "Framework/Application/SlateApplication.h"
#include "UserInterface/Styles/ToroRichTextDecorator.h"
#include "DetailsPanels/ToroStructCustomization.h"
#include "Components/RichTextBlock.h"
#include "DataTypes/ToroText.h"

class FToroTextCustomization final : public FToroStructCustomization
{
	TSharedPtr<IPropertyHandle> TextProperty;
	TStrongObjectPtr<URichTextBlock> Preview;

	static TSharedPtr<SWidget> FindFocusableWidget(const TSharedRef<SWidget>& Widget)
	{
		if (!Widget->GetVisibility().IsVisible() || !Widget->IsEnabled())
		{
			return nullptr;
		}

		if (Widget->SupportsKeyboardFocus())
		{
			return Widget;
		}

		FChildren* Children = Widget->GetChildren();
		for (int32 i = 0; Children && i < Children->Num(); i++)
		{
			if (TSharedPtr<SWidget> Focusable = FindFocusableWidget(Children->GetChildAt(i)))
			{
				return Focusable;
			}
		}
		return nullptr;
	}

	virtual void CustomizeHeader(TSharedRef<IPropertyHandle> StructHandle, FDetailWidgetRow& HeaderRow,
		IPropertyTypeCustomizationUtils& CustomizationUtils) override
	{
		FToroStructCustomization::CustomizeHeader(StructHandle, HeaderRow, CustomizationUtils);
		HeaderRow.NameContent()
		[
			StructHandle->CreatePropertyNameWidget()
		];

		TextProperty = StructHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(FToroText, Text));
		if (!TextProperty || !TextProperty->IsValidHandle())
		{
			return;
		}
		ForwardMetadata(TextProperty);

		Preview.Reset(NewObject<URichTextBlock>(GetTransientPackage()));
		Preview->SetDecorators({UToroRichTextDecorator::StaticClass()});
		Preview->SetDefaultTextStyle(FAppStyle::Get().GetWidgetStyle<FTextBlockStyle>("NormalText"));
		Preview->SetAutoWrapText(true);

		const auto UpdatePreview = [WeakProperty = TWeakPtr<IPropertyHandle>(TextProperty),
			WeakPreview = TWeakObjectPtr(Preview.Get())]
		{
			const TSharedPtr<IPropertyHandle> Prop = WeakProperty.Pin();
			URichTextBlock* PreviewBlock = WeakPreview.Get();
			if (Prop && Prop->IsValidHandle() && PreviewBlock)
			{
				FText Text;
				if (Prop->GetValue(Text) == FPropertyAccess::MultipleValues)
				{
					Text = INVTEXT("Multiple Values");
				}
				else if (Text.IsEmpty())
				{
					Text = Prop->IsEditConst() ? INVTEXT("Empty") : INVTEXT("Click to edit");
				}
				PreviewBlock->SetText(Text);
			}
		};

		UpdatePreview();
		TextProperty->SetOnPropertyValueChanged(FSimpleDelegate::CreateLambda(UpdatePreview));

		static const FSlateRoundedBoxBrush InsetBrush(FStyleColors::Recessed, 4.0f);
		const TSharedRef<SWidget> Editor = TextProperty->CreatePropertyValueWidgetWithCustomization(nullptr);
		const TSharedRef<SWidgetSwitcher> Switcher = SNew(SWidgetSwitcher);
		const TWeakPtr<SWidgetSwitcher> WeakSwitcher = Switcher;

		Switcher->AddSlot()
		[
			SNew(SButton)
			.ContentPadding(0.0f)
			.ButtonStyle(&FAppStyle::Get().GetWidgetStyle<FButtonStyle>("NoBorder"))
			.OnClicked_Lambda([WeakSwitcher, Editor, Property = TextProperty]
			{
				const TSharedPtr<SWidgetSwitcher> PinnedSwitcher = WeakSwitcher.Pin();
				if (!PinnedSwitcher || !Property->IsValidHandle() || Property->IsEditConst())
				{
					return FReply::Handled();
				}

				PinnedSwitcher->SetActiveWidgetIndex(1);
				const TSharedPtr<SWidget> FocusTarget = FindFocusableWidget(Editor);
				PinnedSwitcher->RegisterActiveTimer(0.1f, FWidgetActiveTimerDelegate::CreateLambda(
					[WeakSwitcher](double, float)
					{
						if (const TSharedPtr<SWidgetSwitcher> ActiveSwitcher = WeakSwitcher.Pin())
						{
							if (ActiveSwitcher->HasAnyUserFocusOrFocusedDescendants() ||
								FSlateApplication::Get().AnyMenusVisible())
							{
								return EActiveTimerReturnType::Continue;
							}
							ActiveSwitcher->SetActiveWidgetIndex(0);
						}
						return EActiveTimerReturnType::Stop;
					}));

				return FocusTarget ? FReply::Handled().SetUserFocus(FocusTarget.ToSharedRef()) : FReply::Handled();
			})
			[
				SNew(SBorder)
				.BorderImage(&InsetBrush)
				.Padding(FMargin(6.0f, 3.0f))
				[
					Preview->TakeWidget()
				]
			]
		];
		Switcher->AddSlot()
		[
			Editor
		];

		HeaderRow.ValueContent()
		.MinDesiredWidth(400.0f)
		.HAlign(HAlign_Left)
		[
			Switcher
		];
	}
};
