// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "DetailWidgetRow.h"
#include "DetailCategoryBuilder.h"
#include "Behaviors/ActorBehaviorRef.h"
#include "Behaviors/ActorBehaviorBase.h"
#include "DetailsPanels/ToroClassCustomization.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Images/SImage.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SBoxPanel.h"
#include "Styling/StyleColors.h"
#include "Styling/CoreStyle.h"
#include "Styling/AppStyle.h"

#define LOCTEXT_NAMESPACE "ToroEditor"
class FActorBehaviorCustomization final : public FToroClassCustomization
{
	virtual void CustomizeDetails(IDetailLayoutBuilder& DetailBuilder) override
	{
		TArray<TWeakObjectPtr<UObject>> Objects;
		DetailBuilder.GetObjectsBeingCustomized(Objects);
		if (Objects.Num() != 1 || !Objects[0].IsValid())
		{
			return;
		}

		TArray<TPair<FName, const FActorBehaviorRef*>> References = {};
		if (UActorBehaviorBase* Behavior = Cast<UActorBehaviorBase>(Objects[0].Get()))
		{
			Behavior->GetDependencies(References);
		}

		if (References.IsEmpty())
		{
			return;
		}

		IDetailCategoryBuilder& Dependencies = DetailBuilder.EditCategory(TEXT("Dependencies"),
			LOCTEXT("ActorBehaviorDependencies", "Dependencies"), ECategoryPriority::Important);

		for (const TPair<FName, const FActorBehaviorRef*>& Reference : References)
		{
			if (Reference.Key.IsNone() || !Reference.Value)
			{
				continue;
			}

			const bool bRequired = Reference.Value->IsRequired();
			const FText Label = FText::FromString(FName::NameToDisplayString(Reference.Key.ToString(), false));

			FDetailWidgetRow& DependencyRow = Dependencies.AddCustomRow(Label);
			DependencyRow.NameContent()
			[
				SNew(SHorizontalBox)
				.ToolTipText(FText::FromString(GetNameSafe(Reference.Value->GetClass())))
				+ SHorizontalBox::Slot()
				.VAlign(VAlign_Center)
				.HAlign(HAlign_Fill)
				.AutoWidth()
				[
					SNew(STextBlock)
					.Font(IDetailLayoutBuilder::GetDetailFont())
					.Text(Label)
				]
				+ SHorizontalBox::Slot()
				.VAlign(VAlign_Center)
				.HAlign(HAlign_Fill)
				.AutoWidth()
				[
					SNew(STextBlock)
					.Font(IDetailLayoutBuilder::GetDetailFontBold())
					.Text(LOCTEXT("ActorBehaviorRefRequired", " (Required)"))
					.Visibility(bRequired ? EVisibility::Visible : EVisibility::Collapsed)
				]
			];

			const UActorBehaviorBase* Behavior = Reference.Value->Fetch();
			const bool bFound = IsValid(Behavior);
			const FGuid BehaviorId = bFound ? Behavior->GetBehaviorId() : FGuid();

			static const FSlateRoundedBoxBrush InsetBrush(FStyleColors::Recessed, 4.0f);
			DependencyRow.ValueContent()
			[
				SNew(SHorizontalBox)
				.ToolTipText(FText::FromString(BehaviorId.ToString()))
				+SHorizontalBox::Slot()
				.VAlign(VAlign_Center)
				.HAlign(HAlign_Fill)
				.AutoWidth()
				[
					SNew(SBox)
					.WidthOverride(20.0f)
					.HeightOverride(20.0f)
					[
						SNew(SImage)
						.Image(FAppStyle::GetBrush(TEXT("Icons.ArrowRight")))
						.ColorAndOpacity(FSlateColor::UseForeground())
					]
				]
				+SHorizontalBox::Slot()
				.VAlign(VAlign_Center)
				.HAlign(HAlign_Fill)
				.Padding(5.0f, 0.0f)
				[
					SNew(SBorder)
					.BorderImage(&InsetBrush)
					.Padding(FMargin(8.0f, 3.0f))
					[
						SNew(STextBlock)
						.Text(bFound
							? LOCTEXT("ActorBehaviorRefValid", "Found")
							: LOCTEXT("ActorBehaviorRefInvalid", "Missing"))
						.Font(FCoreStyle::GetDefaultFontStyle(TEXT("Mono"), 10.0f))
						.ColorAndOpacity(bFound ? FLinearColor::Green : FLinearColor::Red)
						.OverflowPolicy(ETextOverflowPolicy::Ellipsis)
					]
				]
			];
		}

		DetailBuilder.SortCategories([](const TMap<FName, IDetailCategoryBuilder*>& Categories)
		{
			const TArray<FName> Ordered = {
				TEXT("Dependencies"),
				TEXT("Settings")
			};

			for (int32 i = 0; i < Ordered.Num(); i++)
			{
				if (IDetailCategoryBuilder* const* CategoryBuilder = Categories.Find(Ordered[i]))
				{
					(*CategoryBuilder)->SetSortOrder(1900 + i);
				}
			}
		});
	}
};
#undef LOCTEXT_NAMESPACE