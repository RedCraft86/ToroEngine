// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Editor.h"
#include "Engine/Blueprint.h"
#include "Widgets/SBoxPanel.h"
#include "PropertyHandle.h"
#include "DetailWidgetRow.h"
#include "ScopedTransaction.h"
#include "ClassViewerFilter.h"
#include "ClassViewerModule.h"
#include "IDetailPropertyRow.h"
#include "IPropertyUtilities.h"
#include "DetailLayoutBuilder.h"
#include "Modules/ModuleManager.h"
#include "IDetailChildrenBuilder.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Input/SComboButton.h"
#include "PropertyCustomizationHelpers.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "Subsystems/AssetEditorSubsystem.h"
#include "DetailsPanels/ToroStructCustomization.h"
#include "DetailsPanels/Struct/ToroDetailsCustomizationUtils.h"
#include "GameConditions/GameConditionBase.h"
#include "GameConditions/GameConditionList.h"

#define STRUCT_NAME FGameConditionList
class FGameConditionListCustomization final : public FToroStructCustomization
{
	class FGameConditionClassFilter final : public IClassViewerFilter
	{
	public:

		static constexpr EClassFlags ExcludedFlags = CLASS_Abstract | CLASS_Deprecated | CLASS_NewerVersionExists;

		virtual bool IsClassAllowed(const FClassViewerInitializationOptions&,
			const UClass* Class, TSharedRef<FClassViewerFilterFuncs>) override
		{
			return Class
				&& Class->IsChildOf(UGameConditionBase::StaticClass())
				&& !Class->HasAnyClassFlags(ExcludedFlags);
		}

		virtual bool IsUnloadedClassAllowed(const FClassViewerInitializationOptions&,
			const TSharedRef<const IUnloadedBlueprintData> ClassData, TSharedRef<FClassViewerFilterFuncs>) override
		{
			return ClassData->IsChildOf(UGameConditionBase::StaticClass())
				&& !ClassData->HasAnyClassFlags(ExcludedFlags);
		}
	};

	virtual void CustomizeHeader(TSharedRef<IPropertyHandle> StructHandle, FDetailWidgetRow& HeaderRow,
		IPropertyTypeCustomizationUtils& CustomizationUtils) override
	{
		if (StructHandle->GetNumOuterObjects() != 1)
		{
			return;
		}

		GET_STRUCT_PROPERTY_VAR_NS(Conditions, Conditions);
		if (!Conditions.IsValid() || !Conditions->IsValidHandle())
		{
			return;
		}

		auto OnClassPicked = [StructHandle, Conditions,
			WeakUtilities = TWeakPtr<IPropertyUtilities>(CustomizationUtils.GetPropertyUtilities())]
			(UClass* PickedClass)
			{
				if (!Conditions.IsValid() || !Conditions->IsValidHandle() || Conditions->IsEditConst()
					|| !PickedClass || PickedClass->HasAnyClassFlags(FGameConditionClassFilter::ExcludedFlags))
				{
					return;
				}

				TArray<UObject*> Outers;
				StructHandle->GetOuterObjects(Outers);

				TArray<void*> StructData;
				StructHandle->AccessRawData(StructData);
				if (Outers.Num() != 1 || !Outers[0]
					|| StructData.Num() != 1 || !StructData[0])
				{
					return;
				}

				FGameConditionList* ConditionList = static_cast<FGameConditionList*>(StructData[0]);

				const FScopedTransaction Transaction(NSLOCTEXT("GameConditions", "Add", "Add Game Condition"));

				Conditions->NotifyPreChange();
				ConditionList->AddCondition(Outers[0], PickedClass, RF_Transactional);
				Conditions->NotifyPostChange(EPropertyChangeType::ArrayAdd);
				Conditions->NotifyFinishedChangingProperties();

				if (WeakUtilities.IsValid())
				{
					WeakUtilities.Pin()->RequestForceRefresh();
				}
			};

		const TSharedRef<SWidget> NameWidget = StructHandle->CreatePropertyNameWidget();
		NameWidget->SetToolTipText(StructHandle->GetToolTipText());

		HeaderRow.NameContent()
		[
			NameWidget
		]
		.ValueContent()
		[
			SNew(SHorizontalBox)
			+SHorizontalBox::Slot()
			.VAlign(VAlign_Center)
			.HAlign(HAlign_Left)
			.AutoWidth()
			[
				SNew(SComboButton)
				.ButtonContent()
				[
					SNew(STextBlock)
					.Text(INVTEXT("Add Condition..."))
				]
				.OnGetMenuContent_Lambda([OnClassPicked]()
				{
					FClassViewerInitializationOptions Options;
					Options.Mode = EClassViewerMode::ClassPicker;
					Options.DisplayMode = EClassViewerDisplayMode::TreeView;
					Options.NameTypeToDisplay = EClassViewerNameTypeToDisplay::DisplayName;
					Options.ClassFilters.Add(MakeShared<FGameConditionClassFilter>());
					Options.bShowUnloadedBlueprints = true;
					Options.bShowNoneOption = false;

					return FModuleManager::LoadModuleChecked<FClassViewerModule>("ClassViewer")
						.CreateClassViewer(Options, FOnClassPicked::CreateLambda(OnClassPicked));
				})
				.IsEnabled(!Conditions->IsEditConst())
			]
			+SHorizontalBox::Slot()
			.VAlign(VAlign_Center)
			.HAlign(HAlign_Left)
			.Padding(2.0f, 0.0f)
			.AutoWidth()
			[
				PropertyCustomizationHelpers::MakeNewBlueprintButton(
					FSimpleDelegate::CreateLambda([OnClassPicked]()
					{
						UBlueprint* BP = FKismetEditorUtilities::CreateBlueprintFromClass(
							INVTEXT("New Game Condition Blueprint"), UGameConditionBase::StaticClass(), TEXT("BP_GameCondition")
						);

						if (BP && BP->GeneratedClass)
						{
							OnClassPicked(BP->GeneratedClass);
							GEditor->GetEditorSubsystem<UAssetEditorSubsystem>()->OpenEditorForAsset(BP);
						}
					}),
					INVTEXT("Create New Condition"),
					!Conditions->IsEditConst()
				)
			]
		];
	}

	virtual void CustomizeChildren(TSharedRef<IPropertyHandle> StructHandle, IDetailChildrenBuilder& ChildBuilder,
		IPropertyTypeCustomizationUtils& CustomizationUtils) override
	{
		GET_STRUCT_PROPERTY_VAR_NS(Conditions, Conditions);
		if (!Conditions.IsValid() || !Conditions->IsValidHandle())
		{
			return;
		}

		if (StructHandle->GetNumOuterObjects() != 1)
		{
			ChildBuilder.AddProperty(Conditions.ToSharedRef());
			return;
		}

		const TSharedPtr<IPropertyHandleArray> ConditionArray = Conditions->AsArray();
		if (!ConditionArray.IsValid())
		{
			return;
		}

		uint32 NumElements = 0;
		if (ConditionArray->GetNumElements(NumElements) != FPropertyAccess::Success)
		{
			return;
		}

		const TSharedPtr<IPropertyUtilities> Utilities = CustomizationUtils.GetPropertyUtilities();
		for (uint32 Index = 0; Index < NumElements; Index++)
		{
			UObject* Condition = nullptr;
			if (ConditionArray->GetElement(Index)->GetValue(Condition) != FPropertyAccess::Success)
			{
				continue;
			}

			if (!IsValid(Condition))
			{
				ChildBuilder.AddCustomRow(INVTEXT("Invalid"))
				.NameContent()
				.HAlign(HAlign_Left)
				.VAlign(VAlign_Center)
				[
					SNew(STextBlock)
					.Font(IDetailLayoutBuilder::GetDetailFontBold())
					.Text(FText::Format(INVTEXT("[{0}] Invalid"), Index))
				]
				.ValueContent()
				[
					ToroDetailsCustomizationUtils::CreateArrayEntryButtons(Utilities, ConditionArray, Index)
				];
				continue;
			}

			const TArray<UObject*> Objects{Condition};
			IDetailPropertyRow* PropertyRow = ChildBuilder.AddExternalObjects(Objects, FAddPropertyParams()
				.AllowChildren(true).HideRootObjectNode(false).UniqueId(Condition->GetFName()));

			if (!PropertyRow)
			{
				continue;
			}

			const UClass* ConditionClass = Condition->GetClass();
			PropertyRow->CustomWidget(true).NameContent()
			[
				SNew(STextBlock)
				.Font(IDetailLayoutBuilder::GetDetailFontBold())
				.Text(FText::Format(INVTEXT("[{0}] {1}"), Index, ConditionClass->GetDisplayNameText()))
				.ToolTipText(ConditionClass->GetToolTipText())
			]
			.ValueContent()
			[
				ToroDetailsCustomizationUtils::CreateArrayEntryButtons(Utilities, ConditionArray, Index)
			];
		}
	}
};
#undef STRUCT_NAME
