// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Templates/SubclassOf.h"
#include "ItemFragment.generated.h"

class UItemFragmentWidget;
#if WITH_EDITOR
class FDataValidationContext;
#endif

/**
 * Base type for fragments that add data and presentation settings to an item definition.
 * Store a concrete derived fragment in the item definition.
 */
USTRUCT(BlueprintInternalUseOnly, meta = (Hidden))
struct TOROSYSTEMS_API FItemFragment
{
	GENERATED_BODY()

	FItemFragment() = default;
	virtual ~FItemFragment() = default;

	/** Optional detail widget class, subject to the inventory's fragment widget configuration. */
	UPROPERTY()
	TSubclassOf<UItemFragmentWidget> DetailWidget = nullptr;

	/** Hides the item's thumbnail in the inventory details view when true. */
	UPROPERTY()
	bool bHideThumbnail = false;

	/** Amount added to the item's base inventory priority. */
	UPROPERTY()
	int32 PriorityOffset = 0;

#if WITH_EDITOR

	/**
	 * Validates this fragment for use in an item definition.
	 * The base implementation reports an error and returns false.
	 */
	virtual bool Validate(FDataValidationContext& Context) const;
#endif
};
