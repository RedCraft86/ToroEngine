// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "AssetTypes/ToroAssetClassFilter.h"
#include "Engine/Blueprint.h"

bool FToroAssetClassFilter::IsClassAllowed(const FClassViewerInitializationOptions& InitOptions,
	const UClass* CheckClass, TSharedRef<FClassViewerFilterFuncs> FilterFuncs)
{
	if (CheckClass->HasAnyClassFlags(DisallowedClassFlags) || !CheckClass->CanCreateAssetOfClass()
		|| FilterFuncs->IfInChildOfClassesSet(AllowedBaseClasses, CheckClass) == EFilterReturn::Failed)
	{
		return false;
	}

	if (bDisallowBlueprints && IsValid(Cast<UBlueprint>(CheckClass->ClassGeneratedBy)))
	{
		return false;
	}

	return true;
}

bool FToroAssetClassFilter::IsUnloadedClassAllowed(const FClassViewerInitializationOptions& InitOptions,
	const TSharedRef<const IUnloadedBlueprintData> UnloadedClassData, TSharedRef<FClassViewerFilterFuncs> FilterFuncs)
{
	return !bDisallowBlueprints
		&& !UnloadedClassData->HasAnyClassFlags(DisallowedClassFlags)
		&& FilterFuncs->IfInChildOfClassesSet(AllowedBaseClasses, UnloadedClassData) != EFilterReturn::Failed;
}
