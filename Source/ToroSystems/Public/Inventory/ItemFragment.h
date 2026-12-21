// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "DataTypes/ToroText.h"
#include "UObject/SoftObjectPtr.h"
#include "ItemFragment.generated.h"

class UTexture2D;
class AEquipmentActor;
#if WITH_EDITOR
class FDataValidationContext;
#endif

/**
 * Base for typed data attached to an item definition.
 * Derive a reflected fragment struct to add item-specific data and validation.
 */
USTRUCT(BlueprintInternalUseOnly)
struct FItemFragment
{
	GENERATED_BODY()

	virtual ~FItemFragment() = default;

	/** Added to the item's base sort priority. Lower priorities appear first in the inventory. */
	float PriorityOffset = 0.0f;

#if WITH_EDITOR
	/** Reports configuration errors to Context and returns whether the fragment is valid. */
	virtual bool Validate(FDataValidationContext& Context) const;
#endif
};

/**
 * Adds readable content to an inventory item.
 * Supply body text, a content image, or both.
 */
USTRUCT(BlueprintInternalUseOnly)
struct FItemTextFragment final : public FItemFragment
{
	GENERATED_BODY()

	/** Optional heading shown above the readable content. */
	UPROPERTY(EditAnywhere, Category = Archive)
	FText Title;

	/** Optional localized body text that can contain Toro rich-text markup. */
	UPROPERTY(EditAnywhere, Category = Archive, meta = (MultiLine = true))
	FToroText BodyText;

	/** Optional illustration shown with the readable content. */
	UPROPERTY(EditAnywhere, Category = Archive)
	TSoftObjectPtr<UTexture2D> ContentImage;

	FItemTextFragment()
	{
		PriorityOffset = +2.0f;
	}

#if WITH_EDITOR
	virtual bool Validate(FDataValidationContext& Context) const override;
#endif
};

/**
 * Makes an inventory item equippable by specifying its equipment actor.
 * The inventory spawns the actor when the item is equipped.
 */
USTRUCT(BlueprintInternalUseOnly)
struct FItemEquipmentFragment final : public FItemFragment
{
	GENERATED_BODY()

	/** Concrete equipment actor class to spawn for this item. */
	UPROPERTY(EditAnywhere, Category = Equipment, NoClear, meta = (AllowAbstract = false))
	TSoftClassPtr<AEquipmentActor> EquipmentClass;

	FItemEquipmentFragment()
	{
		PriorityOffset = -5.0f;
	}

#if WITH_EDITOR
	virtual bool Validate(FDataValidationContext& Context) const override;
#endif
};
