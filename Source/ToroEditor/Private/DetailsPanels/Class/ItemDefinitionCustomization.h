// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "DetailWidgetRow.h"
#include "DetailCategoryBuilder.h"
#include "InstancedStructDetails.h"
#include "Widgets/Text/STextBlock.h"
#include "DetailsPanels/ToroClassCustomization.h"
#include "Inventory/ItemDefinition.h"

#define CLASS_NAME UItemDefinition
#define LOCTEXT_NAMESPACE "ToroInventory"
class FItemDefinitionCustomization final : public FToroClassCustomization
{
	class FFragmentEntryBuilder final : public FInstancedStructDataDetails
	{
	public:

		FFragmentEntryBuilder(
			TSharedRef<IPropertyHandle> InHandle,
			TSharedPtr<IPropertyHandleArray> InArray,
			TSharedRef<IPropertyUtilities> InUtilities,
			FText InName,
			FText InTooltip,
			uint32 InIndex)
			: FInstancedStructDataDetails(InHandle)
			, Index(InIndex)
			, Array(InArray)
			, Utilities(InUtilities)
			, DisplayName(InName)
			, TooltipText(InTooltip)
			, RowName(*FString::Printf(TEXT("ItemFragment_%u"), InIndex))
		{}

	private:

		uint32 Index;
		TSharedPtr<IPropertyHandleArray> Array;
		TWeakPtr<IPropertyUtilities> Utilities;
		FText DisplayName;
		FText TooltipText;
		FName RowName;

		virtual FName GetName() const override
		{
			return RowName;
		}

		virtual void GenerateHeaderRowContent(FDetailWidgetRow& Row) override
		{
			uint32 NumElements;
			Array->GetNumElements(NumElements);

			Row.NameContent()
			[
				SNew(STextBlock)
				.ToolTipText(TooltipText)
				.Text(FText::Format(LOCTEXT("FragmentName", "[{0}] {1}"), Index, DisplayName))
				.Font(IDetailLayoutBuilder::GetDetailFontBold())
			]
			.ValueContent()
			[
				SNew(SHorizontalBox)
				+SHorizontalBox::Slot()
				.HAlign(HAlign_Left)
				.AutoWidth()
				[
					PropertyCustomizationHelpers::MakeDeleteButton(FSimpleDelegate::CreateLambda([this]()
					{
						if (Array.IsValid())
						{
							if (Array->DeleteItem(Index) == FPropertyAccess::Success && Utilities.IsValid())
							{
								Utilities.Pin()->RequestForceRefresh();
							}
						}
					}))
				]
				+SHorizontalBox::Slot()
				.HAlign(HAlign_Left)
				.AutoWidth()
				[
					PropertyCustomizationHelpers::MakeCustomButton(
						FAppStyle::GetBrush("Icons.ArrowUp"),
						FSimpleDelegate::CreateLambda([this]()
						{
							if (Array.IsValid() && Index > 0)
							{
								if (Array->MoveElementTo(Index, Index - 1) == FPropertyAccess::Success
									&& Utilities.IsValid())
								{
									Utilities.Pin()->RequestForceRefresh();
								}
							}
						}),
						INVTEXT("Move Up"),
						Index > 0
					)
				]
				+SHorizontalBox::Slot()
				.HAlign(HAlign_Left)
				.AutoWidth()
				[
					PropertyCustomizationHelpers::MakeCustomButton(
						FAppStyle::GetBrush("Icons.ArrowDown"),
						FSimpleDelegate::CreateLambda([this, NumElements]()
						{
							if (Array.IsValid() && Index < NumElements - 1)
							{
								if (Array->MoveElementTo(Index, Index + 1) == FPropertyAccess::Success
									&& Utilities.IsValid())
								{
									Utilities.Pin()->RequestForceRefresh();
								}
							}
						}),
						INVTEXT("Move Down"),
						Index < NumElements - 1
					)
				]
			];
		}
	};

	virtual void CustomizeDetails(IDetailLayoutBuilder& DetailBuilder) override
	{
		// Moves this category to the top
		DetailBuilder.EditCategory(TEXT("Item"), LOCTEXT("Item", "Item"), ECategoryPriority::Important);

		IDetailCategoryBuilder& Category = DetailBuilder.EditCategory(
			TEXT("Fragments"), LOCTEXT("Fragments", "Fragments")
		);

		GET_CLASS_PROPERTY_VAR_NS(Fragments, Fragments);
		const TSharedPtr<IPropertyHandleArray> FragmentArray = Fragments->AsArray();
		if (!FragmentArray.IsValid())
		{
			return;
		}

		TSharedRef<IPropertyUtilities> Utilities = DetailBuilder.GetPropertyUtilities();

		TArray<const UScriptStruct*> FragmentTypes;
		const UScriptStruct* FragmentStruct = FItemFragment::StaticStruct();
		for (TObjectIterator<UScriptStruct> It; It; ++It)
		{
			const UScriptStruct* Struct = *It;
			if (Struct && Struct != FragmentStruct && Struct->IsChildOf(FragmentStruct))
			{
				FragmentTypes.Add(Struct);
			}
		}

		auto AddInvalidRow = [&Category](uint32 Index)
		{
			Category.AddCustomRow(LOCTEXT("InvalidFragment", "Invalid Fragment"))
			.WholeRowContent()
			.HAlign(HAlign_Left)
			.VAlign(VAlign_Center)
			[
				SNew(STextBlock)
				.Font(IDetailLayoutBuilder::GetDetailFontBold())
				.Text(FText::Format(LOCTEXT("InvalidFragmentIdx", "[{0}] Invalid Fragment"), Index))
			];
		};

		uint32 NumFragments = 0;
		FragmentArray->GetNumElements(NumFragments);
		for (uint32 i = 0; i < NumFragments; i++)
		{
			const TSharedRef<IPropertyHandle> Entry = FragmentArray->GetElement(i);

			TArray<const void*> Values;
			Entry->AccessRawData(Values);
			if (Values.Num() != 1 || !Values[0])
			{
				AddInvalidRow(i);
				continue;
			}

			const TInstancedStruct<FItemFragment>* Instance =
				static_cast<const TInstancedStruct<FItemFragment>*>(Values[0]);
			if (!Instance)
			{
				AddInvalidRow(i);
				continue;
			}

			const UScriptStruct* Struct = Instance ? Instance->GetScriptStruct() : nullptr;
			if (!Struct)
			{
				AddInvalidRow(i);
				continue;
			}

			FragmentTypes.Remove(Struct);
			Category.AddCustomBuilder(MakeShared<FFragmentEntryBuilder>(
				Entry,
				FragmentArray,
				Utilities,
				Struct->GetDisplayNameText(),
				Struct->GetToolTipText(),
				i
			));
		}

		if (NumFragments == 0)
		{
			Category.AddCustomRow(LOCTEXT("NoFragment", "No Fragments"))
			.WholeRowContent()
			.HAlign(HAlign_Left)
			.VAlign(VAlign_Center)
			[
				SNew(STextBlock)
				.Font(IDetailLayoutBuilder::GetDetailFontBold())
				.Text(LOCTEXT("NoFragmentText", "No fragments, use the combo box to add some."))
			];
		}

		FragmentTypes.Sort([](const UScriptStruct& A, const UScriptStruct& B)
		{
			return A.GetDisplayNameText().CompareTo(B.GetDisplayNameText()) < 0;
		});

		auto AddFragment = [Fragments, PropertyUtils = Utilities.ToWeakPtr()](const UScriptStruct* Type)
		{
			TArray<void*> Values;
			Fragments->AccessRawData(Values);
			if (Values.Num() != 1 || !Values[0])
			{
				return;
			}

			TArray<TInstancedStruct<FItemFragment>>* Items =
				static_cast<TArray<TInstancedStruct<FItemFragment>>*>(Values[0]);
			if (!Items)
			{
				return;
			}

			Fragments->NotifyPreChange();
			Items->AddDefaulted_GetRef().InitializeAsScriptStruct(Type);
			Fragments->NotifyPostChange(EPropertyChangeType::ArrayAdd);
			Fragments->NotifyFinishedChangingProperties();
			if (PropertyUtils.IsValid())
			{
				PropertyUtils.Pin()->RequestForceRefresh();
			}
		};

		Category.HeaderContent(
			SNew(SHorizontalBox)
			+SHorizontalBox::Slot()
			.VAlign(VAlign_Center)
			.HAlign(HAlign_Fill)
			.FillWidth(0.4f)
			[
				SNew(STextBlock)
				.Font(IDetailLayoutBuilder::GetDetailFont())
				.Text(LOCTEXT("Fragments", "Fragments"))
			]
			+SHorizontalBox::Slot()
			.VAlign(VAlign_Center)
			.HAlign(HAlign_Fill)
			.MaxWidth(500.0f)
			.FillWidth(0.6f)
			[
				SNew(SComboButton)
				.IsEnabled(!FragmentTypes.IsEmpty() && !Fragments->IsEditConst())
				.ButtonContent()
				[
					SNew(STextBlock)
					.Text(LOCTEXT("AddFragment", "Add Fragment..."))
				]
				.OnGetMenuContent_Lambda([FragmentTypes, AddFragment]() -> TSharedRef<SWidget>
				{
					FMenuBuilder Menu(true, nullptr);
					for (const UScriptStruct* Type : FragmentTypes)
					{
						Menu.AddMenuEntry(
							Type->GetDisplayNameText(),
							Type->GetToolTipText(),
							FSlateIcon(),
							FUIAction(FExecuteAction::CreateLambda([AddFragment, Type]()
							{
								AddFragment(Type);
							}))
						);
					}

					return Menu.MakeWidget();
				})
			]
		, true);
	}
};
#undef LOCTEXT_NAMESPACE
#undef CLASS_NAME