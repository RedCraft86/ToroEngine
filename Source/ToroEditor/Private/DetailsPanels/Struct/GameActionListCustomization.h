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
#include "GameActions/GameActionBase.h"
#include "GameActions/GameActionList.h"

#define STRUCT_NAME FGameActionList
class FGameActionListCustomization final : public FToroStructCustomization
{
	class FGameActionClassFilter final : public IClassViewerFilter
	{
	public:

		static constexpr EClassFlags ExcludedFlags = CLASS_Abstract | CLASS_Deprecated | CLASS_NewerVersionExists;

		virtual bool IsClassAllowed(const FClassViewerInitializationOptions&,
			const UClass* Class, TSharedRef<FClassViewerFilterFuncs>) override
		{
			return Class
				&& Class->IsChildOf(UGameActionBase::StaticClass())
				&& !Class->HasAnyClassFlags(ExcludedFlags);
		}

		virtual bool IsUnloadedClassAllowed(const FClassViewerInitializationOptions&,
			const TSharedRef<const IUnloadedBlueprintData> ClassData, TSharedRef<FClassViewerFilterFuncs>) override
		{
			return ClassData->IsChildOf(UGameActionBase::StaticClass())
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

		GET_STRUCT_PROPERTY_VAR_NS(Actions, Actions);
		if (!Actions.IsValid() || !Actions->IsValidHandle())
		{
			return;
		}

		auto OnClassPicked = [StructHandle, Actions,
			WeakUtilities = TWeakPtr<IPropertyUtilities>(CustomizationUtils.GetPropertyUtilities())]
			(UClass* PickedClass)
			{
				if (!Actions.IsValid() || !Actions->IsValidHandle() || Actions->IsEditConst()
					|| !PickedClass || PickedClass->HasAnyClassFlags(FGameActionClassFilter::ExcludedFlags))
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

				FGameActionList* ActionList = static_cast<FGameActionList*>(StructData[0]);

				const FScopedTransaction Transaction(NSLOCTEXT("GameActions", "Add", "Add Game Action"));

				Actions->NotifyPreChange();
				ActionList->AddAction(Outers[0], PickedClass, RF_Transactional);
				Actions->NotifyPostChange(EPropertyChangeType::ArrayAdd);
				Actions->NotifyFinishedChangingProperties();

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
					.Text(INVTEXT("Add Action..."))
				]
				.OnGetMenuContent_Lambda([OnClassPicked]()
				{
					FClassViewerInitializationOptions Options;
					Options.Mode = EClassViewerMode::ClassPicker;
					Options.DisplayMode = EClassViewerDisplayMode::TreeView;
					Options.NameTypeToDisplay = EClassViewerNameTypeToDisplay::DisplayName;
					Options.ClassFilters.Add(MakeShared<FGameActionClassFilter>());
					Options.bShowUnloadedBlueprints = true;
					Options.bShowNoneOption = false;

					return FModuleManager::LoadModuleChecked<FClassViewerModule>("ClassViewer")
						.CreateClassViewer(Options, FOnClassPicked::CreateLambda(OnClassPicked));
				})
				.IsEnabled(!Actions->IsEditConst())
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
							INVTEXT("New Game Action Blueprint"), UGameActionBase::StaticClass(), TEXT("BP_GameAction")
						);

						if (BP && BP->GeneratedClass)
						{
							OnClassPicked(BP->GeneratedClass);
							GEditor->GetEditorSubsystem<UAssetEditorSubsystem>()->OpenEditorForAsset(BP);
						}
					}),
					INVTEXT("Create New Action"),
					!Actions->IsEditConst()
				)
			]
		];
	}

	virtual void CustomizeChildren(TSharedRef<IPropertyHandle> StructHandle, IDetailChildrenBuilder& ChildBuilder,
		IPropertyTypeCustomizationUtils& CustomizationUtils) override
	{
		GET_STRUCT_PROPERTY_VAR_NS(Actions, Actions);
		if (!Actions.IsValid() || !Actions->IsValidHandle())
		{
			return;
		}

		if (StructHandle->GetNumOuterObjects() != 1)
		{
			ChildBuilder.AddProperty(Actions.ToSharedRef());
			return;
		}

		const TSharedPtr<IPropertyHandleArray> ActionArray = Actions->AsArray();
		if (!ActionArray.IsValid())
		{
			return;
		}

		uint32 NumElements = 0;
		if (ActionArray->GetNumElements(NumElements) != FPropertyAccess::Success)
		{
			return;
		}

		const TSharedPtr<IPropertyUtilities> Utilities = CustomizationUtils.GetPropertyUtilities();
		for (uint32 Index = 0; Index < NumElements; Index++)
		{
			UObject* Action = nullptr;
			if (ActionArray->GetElement(Index)->GetValue(Action) != FPropertyAccess::Success)
			{
				continue;
			}

			if (!IsValid(Action))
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
					ToroDetailsCustomizationUtils::CreateArrayEntryButtons(Utilities, ActionArray, Index)
				];
				continue;
			}

			const TArray<UObject*> Objects{Action};
			IDetailPropertyRow* PropertyRow = ChildBuilder.AddExternalObjects(Objects, FAddPropertyParams()
				.AllowChildren(true).HideRootObjectNode(false).UniqueId(Action->GetFName()));

			if (!PropertyRow)
			{
				continue;
			}

			const UClass* ActionClass = Action->GetClass();
			PropertyRow->CustomWidget(true).NameContent()
			[
				SNew(STextBlock)
				.Font(IDetailLayoutBuilder::GetDetailFontBold())
				.Text(FText::Format(INVTEXT("[{0}] {1}"), Index, ActionClass->GetDisplayNameText()))
				.ToolTipText(ActionClass->GetToolTipText())
			]
			.ValueContent()
			[
				ToroDetailsCustomizationUtils::CreateArrayEntryButtons(Utilities, ActionArray, Index)
			];
		}
	}
};
#undef STRUCT_NAME
