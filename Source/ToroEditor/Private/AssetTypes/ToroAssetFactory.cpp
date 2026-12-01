// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "AssetTypes/ToroAssetFactory.h"
#include "AssetTypes/ToroAssetClassFilter.h"
#include "Kismet2/SClassPickerDialog.h"
#include "DataAssets/ToroDataAsset.h"
#include "Modules/ModuleManager.h"
#include "ClassViewerModule.h"
#include "ObjectTools.h"
#include "Misc/Paths.h"

UToroAssetFactory::UToroAssetFactory()
{
	bCreateNew = true;
	bUsePicker = false;
	bEditAfterNew = true;
	SupportedClass = UToroDataAsset::StaticClass();
}

bool UToroAssetFactory::ConfigureProperties()
{
	AssetClass = nullptr;
	if (!ensureMsgf(IsValid(SupportedClass) && SupportedClass->IsChildOf(UToroDataAsset::StaticClass()),
		TEXT("%s's supported class is invalid or not a subtype of UToroDataAsset."), *GetClass()->GetName()))
	{
		return false;
	}

	if (bUsePicker)
	{
		// Ensure the class viewer module is available before opening the picker.
		FModuleManager::LoadModuleChecked<FClassViewerModule>(TEXT("ClassViewer"));

		FClassViewerInitializationOptions Options;
		Options.Mode = EClassViewerMode::ClassPicker;
		Options.NameTypeToDisplay = EClassViewerNameTypeToDisplay::DisplayName;

		const TSharedPtr<FToroAssetClassFilter> Filter = MakeShared<FToroAssetClassFilter>(SupportedClass);
		Options.ClassFilters.Add(Filter.ToSharedRef());

		UClass* ChosenClass = nullptr;
		if (!SClassPickerDialog::PickClass(
			NSLOCTEXT("EditorFactories", "CreateDataAssetOptions", "Pick Class For Data Asset Instance"),
			Options, ChosenClass, SupportedClass))
		{
			return false;
		}

		if (!IsValid(ChosenClass) || !ChosenClass->IsChildOf(SupportedClass)
			|| ChosenClass->HasAnyClassFlags(FToroAssetClassFilter::BadClassFlags))
		{
			return false;
		}

		AssetClass = ChosenClass;
		return true;
	}

	if (SupportedClass->HasAnyClassFlags(FToroAssetClassFilter::BadClassFlags)
		|| !SupportedClass->CanCreateAssetOfClass())
	{
		return false;
	}

	AssetClass = SupportedClass;
	return true;
}

FString UToroAssetFactory::GetDefaultNewAssetName() const
{
	if (!AssetName.IsEmpty())
	{
		return TEXT("New") + ObjectTools::SanitizeObjectName(FPaths::MakeValidFileName(AssetName));
	}

	const UClass* ClassType = AssetClass ? AssetClass.Get() : GetSupportedClass();
	if (ensureMsgf(IsValid(ClassType),
		TEXT("'%s' is attempting to create an asset name with an invalid class."), *GetClass()->GetName()))
	{
		return TEXT("New") + ClassType->GetName();
	}

	return Super::GetDefaultNewAssetName();
}

UObject* UToroAssetFactory::FactoryCreateNew(UClass* InClass, UObject* InParent,
	FName InName, EObjectFlags Flags, UObject*, FFeedbackContext*)
{
	if (!ensureMsgf(IsValid(SupportedClass) && SupportedClass->IsChildOf(UToroDataAsset::StaticClass()),
		TEXT("'%s' is attempting to create an asset with an invalid supported class."), *GetClass()->GetName()))
	{
		return nullptr;
	}

	const UClass* Class = AssetClass ? AssetClass.Get() : InClass;
	if (!ensureMsgf(IsValid(Class) && Class->CanCreateAssetOfClass()
		&& !Class->HasAnyClassFlags(FToroAssetClassFilter::BadClassFlags),
			TEXT("'%s' is attempting to create an asset with an invalid class."), *GetClass()->GetName()))
	{
		return nullptr;
	}

	if (!ensureMsgf(Class->IsChildOf(SupportedClass),
		TEXT("'%s' is attempting to create an asset that isn't a subtype of the supported class."),
		*GetClass()->GetName()))
	{
		return nullptr;
	}

	if (!Class->CanCreateAssetOfClass())
	{
		return nullptr;
	}

	return NewObject<UDataAsset>(InParent, Class, InName, Flags | RF_Transactional);
}
