// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "CoreMinimal.h"
#include "Templates/SubclassOf.h"
#include "UObject/SoftObjectPtr.h"
#include "ToroWidgetOverrides.generated.h"

class UUserWidget;

/**
 * Stores soft widget class overrides for a native widget hierarchy.
 * Supply the hierarchy's root class when constructing a set for use.
 */
USTRUCT(BlueprintInternalUseOnly)
struct TOROSYSTEMS_API FToroWidgetOverrides final
{
	GENERATED_BODY()

private:
#if WITH_EDITOR
	friend class FToroWidgetOverridesCustomization;
#endif

	/** Maps native widget classes to their configured replacements. */
	UPROPERTY(EditAnywhere, Category = Overrides)
	TMap<TSoftClassPtr<UUserWidget>, TSoftClassPtr<UUserWidget>> Overrides;

	TSoftClassPtr<UUserWidget> Parent;

public:

	FToroWidgetOverrides() = default;

	/** Sets the root class used to discover native widgets and validate lookups. */
	FToroWidgetOverrides(const TSubclassOf<UUserWidget>& ParentClass);

	/**
	 * Returns the leaves among the loaded native descendants that pass the class filter.
	 * @param ExcludeFlags Classes matching any of these flags are excluded before leaf selection.
	 */
	TArray<UClass*> GetNativeClasses(EClassFlags ExcludeFlags =
		CLASS_Hidden | CLASS_HideDropDown | CLASS_Deprecated | CLASS_NewerVersionExists) const;

	/** Sets or replaces the override for a native class. An empty path clears the override and retains the entry. */
	void Add(const TSubclassOf<UUserWidget>& NativeClass, const FSoftClassPath& OverridePath);

	/**
	 * Resolves the exact entry for a native descendant of the configured root, loading its override synchronously.
	 * Returns the concrete native class if the entry has no usable override, or nullptr if no widget can be resolved.
	 */
	TSubclassOf<UUserWidget> Get(const TSubclassOf<UUserWidget>& NativeClass) const;
};
