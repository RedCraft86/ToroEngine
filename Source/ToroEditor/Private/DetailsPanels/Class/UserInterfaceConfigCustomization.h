// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "IDetailGroup.h"
#include "ClassViewerFilter.h"
#include "IPropertyUtilities.h"
#include "PropertyRestriction.h"
#include "UObject/UObjectHash.h"
#include "DetailsPanels/ToroClassCustomization.h"
#include "UserInterface/Bases/ToroMenuWidget.h"
#include "UserInterface/UserInterfaceConfig.h"

#define LOCTEXT_NAMESPACE "ToroEditor"
#define CLASS_NAME UUserInterfaceConfig
class FUserInterfaceConfigCustomization final : public FToroClassCustomization
{
public:

	FUserInterfaceConfigCustomization()
	{
		bCustomizeTemplate = true;
	}

private:

	static constexpr EClassFlags BadMenuFlags = CLASS_Abstract | CLASS_Deprecated | CLASS_NewerVersionExists;

	class FMenuClassFilter final : public IClassViewerFilter
	{
	public:

		explicit FMenuClassFilter(const UClass* InBaseClass)
			: BaseClass(InBaseClass) 
		{}

		virtual bool IsClassAllowed(const FClassViewerInitializationOptions&,
			const UClass* Class, TSharedRef<FClassViewerFilterFuncs>) override
		{
			return Class->HasAnyClassFlags(CLASS_CompiledFromBlueprint)
				&& !Class->HasAnyClassFlags(BadMenuFlags) && Class->IsChildOf(BaseClass);
		}

		virtual bool IsUnloadedClassAllowed(const FClassViewerInitializationOptions&,
			const TSharedRef<const IUnloadedBlueprintData> Class, TSharedRef<FClassViewerFilterFuncs>) override
		{
			return !Class->HasAnyClassFlags(BadMenuFlags) && Class->IsChildOf(BaseClass);
		}

	private:

		const UClass* BaseClass;
	};

	virtual void CustomizeDetails(IDetailLayoutBuilder& DetailBuilder) override
	{
		TArray<UClass*> MenuClasses;
		GetDerivedClasses(UToroMenuWidget::StaticClass(), MenuClasses, true);
		MenuClasses.RemoveAll([](const UClass* MenuClass)
		{
			return !MenuClass->HasAnyClassFlags(CLASS_Native)
				|| MenuClass->HasAnyClassFlags(CLASS_HideDropDown | CLASS_Deprecated | CLASS_NewerVersionExists);
		});

		TArray<TWeakObjectPtr<UObject>> Objects;
		DetailBuilder.GetObjectsBeingCustomized(Objects);
		if (Objects.IsEmpty() || !Objects[0].IsValid())
		{
			return;
		}

		bool bAddedMenu = false;
		if (UUserInterfaceConfig* Settings = Cast<UUserInterfaceConfig>(Objects[0].Get()))
		{
			const int32 PreviousCount = Settings->MenuWidgets.Num();
			for (UClass* MenuClass : MenuClasses)
			{
				Settings->MenuWidgets.FindOrAdd(TSoftClassPtr<UToroMenuWidget>(MenuClass));
			}

			bAddedMenu |= Settings->MenuWidgets.Num() != PreviousCount;
		}
		
		if (bAddedMenu)
		{
			DetailBuilder.GetPropertyUtilities()->RequestForceRefresh();
			return;
		}

		DetailBuilder.EditCategory(TEXT("Reading")); // Put this category above widgets
		IDetailCategoryBuilder& WidgetsCat = DetailBuilder.EditCategory(TEXT("Widgets"));

		GET_CLASS_PROPERTY_VAR_NS(AutoWidgets, AutoWidgets)
		if (AutoWidgets->IsValidHandle())
		{
			WidgetsCat.AddProperty(AutoWidgets);
		}

		GET_CLASS_PROPERTY_VAR_NS(MenuWidgets, MenuWidgets);
		const TSharedPtr<IPropertyHandleMap> MenuMap = MenuWidgets->AsMap();
		if (!MenuMap.IsValid())
		{
			return;
		}

		IDetailGroup& MenusGroup = WidgetsCat.AddGroup(TEXT("Menus"), LOCTEXT("MenusGroup", "Menus"));
		MenusGroup.SetToolTip(MenuWidgets->GetToolTipText());

		uint32 NumMenus = 0;
		MenuMap->GetNumElements(NumMenus);
		for (uint32 i = 0; i < NumMenus; i++)
		{
			const TSharedRef<IPropertyHandle> Value = MenuMap->GetElement(i);
			const TSharedPtr<IPropertyHandle> Key = Value->GetKeyHandle();

			UObject* KeyObject = nullptr;
			if (!Key.IsValid() || !Key->IsValidHandle()
				|| Key->GetValue(KeyObject) != FPropertyAccess::Success)
			{
				continue;
			}

			const UClass* BaseClass = Cast<UClass>(KeyObject);
			if (!BaseClass)
			{
				continue;
			}

			const TSharedRef<FPropertyRestriction> Restriction = MakeShared<FPropertyRestriction>(
				LOCTEXT("MenuBlueprintRestriction", "Choose a concrete Widget Blueprint derived from this menu class.")
			);
			Restriction->AddClassFilter(MakeShared<FMenuClassFilter>(BaseClass));
			Value->AddRestriction(Restriction);

			const FText Label = BaseClass->GetDisplayNameText();
			MenusGroup.AddWidgetRow()
			.NameContent()
			[
				SNew(STextBlock)
				.Font(IDetailLayoutBuilder::GetDetailFont())
				.Text(Label)
			]
			.ValueContent()
			.MinDesiredWidth(150.0f)
			[
				Value->CreatePropertyValueWidget(false)
			];
		}
	}
};
#undef CLASS_NAME
#undef LOCTEXT_NAMESPACE
