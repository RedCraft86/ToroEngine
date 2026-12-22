// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "IDetailGroup.h"
#include "PropertyHandle.h"
#include "ScopedTransaction.h"
#include "ClassViewerFilter.h"
#include "DetailLayoutBuilder.h"
#include "IDetailChildrenBuilder.h"
#include "Widgets/Text/STextBlock.h"
#include "PropertyCustomizationHelpers.h"
#include "DetailsPanels/ToroStructCustomization.h"
#include "DataTypes/ToroWidgetOverrides.h"
#include "Blueprint/UserWidget.h"

#define STRUCT_NAME FToroWidgetOverrides
class FToroWidgetOverridesCustomization final : public FToroStructCustomization
{
	static constexpr EClassFlags BadWidgetFlags =
		CLASS_Abstract | CLASS_Hidden | CLASS_HideDropDown | CLASS_Deprecated | CLASS_NewerVersionExists;

	class FWidgetClassFilter final : public IClassViewerFilter
	{
	public:

		explicit FWidgetClassFilter(const UClass* InBaseClass)
			: BaseClass(InBaseClass) 
		{}

		virtual bool IsClassAllowed(const FClassViewerInitializationOptions&,
			const UClass* Class, TSharedRef<FClassViewerFilterFuncs>) override
		{
			return Class->HasAnyClassFlags(CLASS_CompiledFromBlueprint)
				&& !Class->HasAnyClassFlags(BadWidgetFlags) && Class->IsChildOf(BaseClass);
		}

		virtual bool IsUnloadedClassAllowed(const FClassViewerInitializationOptions&,
			const TSharedRef<const IUnloadedBlueprintData> Class, TSharedRef<FClassViewerFilterFuncs>) override
		{
			return !Class->HasAnyClassFlags(BadWidgetFlags) && Class->IsChildOf(BaseClass);
		}

	private:

		const UClass* BaseClass;
	};

	virtual void CustomizeChildren(TSharedRef<IPropertyHandle> StructHandle, IDetailChildrenBuilder& ChildBuilder,
		IPropertyTypeCustomizationUtils& CustomizationUtils) override
	{
		TArray<const void*> RawData;
		StructHandle->AccessRawData(RawData);
		if (RawData.Num() != 1 || !RawData[0])
		{
			return;
		}

		const FToroWidgetOverrides* StructPtr = static_cast<const FToroWidgetOverrides*>(RawData[0]);
		if (!StructPtr)
		{
			return;
		}

		// This hides the property from displaying
		GET_STRUCT_PROPERTY_VAR_NS(Overrides, _Overrides)

		auto GetStructPtr = [StructHandle]() -> FToroWidgetOverrides*
		{
			TArray<void*> RawDataArray;
			StructHandle->AccessRawData(RawDataArray);
			return RawDataArray.Num() == 1 && RawDataArray[0]
				? static_cast<FToroWidgetOverrides*>(RawDataArray[0])
				: nullptr;
		};

		IDetailGroup& OverrideGroup = ChildBuilder.AddGroup(
			TEXT("WidgetOverrides"), StructHandle->GetPropertyDisplayName()
		);
		OverrideGroup.SetToolTip(StructHandle->GetToolTipText());

		TArray<UClass*> NativeClasses = StructPtr->GetNativeClasses();
		for (const UClass* NativeClass : NativeClasses)
		{
			if (!NativeClass)
			{
				continue;
			}

			OverrideGroup.AddWidgetRow()
			.NameContent()
			[
				SNew(STextBlock)
				.Font(IDetailLayoutBuilder::GetDetailFont())
				.Text(NativeClass->GetDisplayNameText())
			]
			.ValueContent()
			[
				SNew(SClassPropertyEntryBox)
				.MetaClass(NativeClass)
				.AllowAbstract(false)
				.AllowNone(false)
				.ClassViewerFilters({MakeShared<FWidgetClassFilter>(NativeClass)})
				.SelectedClass_Lambda([GetStructPtr, NativeClass]() -> const UClass*
				{
					const FToroWidgetOverrides* CurrentStruct = GetStructPtr();
					return CurrentStruct ? CurrentStruct->Overrides.FindRef(NativeClass).LoadSynchronous() : nullptr;
				})
				.OnSetClass_Lambda([GetStructPtr, StructHandle, NativeClass](const UClass* NewClass)
				{
					FToroWidgetOverrides* CurrentStruct = GetStructPtr();
					if (!CurrentStruct || StructHandle->IsEditConst())
					{
						return;
					}

					const TSoftClassPtr<UUserWidget> NewOverride{ FSoftObjectPath(NewClass) };
					if (CurrentStruct->Overrides.FindRef(NativeClass) != NewOverride)
					{
						const FScopedTransaction Transaction(
							NSLOCTEXT("ToroWidgetOverrides", "SetOverride", "Set Widget Override")
						);

						StructHandle->NotifyPreChange();
						CurrentStruct->Overrides.Add(NativeClass, NewOverride);
						StructHandle->NotifyPostChange(EPropertyChangeType::ValueSet);
						StructHandle->NotifyFinishedChangingProperties();
					}
				})
			].IsEnabled(!StructHandle->IsEditConst());
		}
	}
};
#undef STRUCT_NAME
