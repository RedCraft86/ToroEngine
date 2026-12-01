// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "ClassViewerFilter.h"

/**
 * Filters asset class pickers to an allowed base class and its descendants.
 * By default, excludes Blueprint classes and classes with BadClassFlags.
 * Subclasses can customize the Blueprint policy, excluded flags, and allowed base classes.
 */
class TOROEDITOR_API FToroAssetClassFilter : public IClassViewerFilter
{
protected:

	bool bDisallowBlueprints;
	EClassFlags DisallowedClassFlags;
	TSet<const UClass*> AllowedBaseClasses;

public:

	/** Default flags that exclude a class from the picker. */
	static constexpr EClassFlags BadClassFlags =
		CLASS_Abstract | CLASS_Deprecated | CLASS_NewerVersionExists | CLASS_HideDropDown;

	/** Uses AllowedClass as the base of the eligible class hierarchy. */
	FToroAssetClassFilter(const UClass* AllowedClass)
		: bDisallowBlueprints(true)
		, DisallowedClassFlags(BadClassFlags)
		, AllowedBaseClasses({ AllowedClass })
	{}

	virtual bool IsClassAllowed(const FClassViewerInitializationOptions& InitOptions,
		const UClass* CheckClass, TSharedRef<FClassViewerFilterFuncs> FilterFuncs) override;

	virtual bool IsUnloadedClassAllowed(const FClassViewerInitializationOptions& InitOptions,
		const TSharedRef<const IUnloadedBlueprintData> UnloadedClassData,
		TSharedRef<FClassViewerFilterFuncs> FilterFuncs) override;
};
