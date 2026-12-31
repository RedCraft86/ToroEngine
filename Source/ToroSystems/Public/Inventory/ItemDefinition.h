// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include <type_traits>
#include "ItemFragment.h"
#include "DataTypes/ToroText.h"
#include "DataAssets/ToroDataAsset.h"
#include "UObject/SoftObjectPtr.h"
#include "Templates/Models.h"
#include "Templates/UnrealTypeTraits.h"
#include "Concepts/StaticStructProvider.h"
#include "Internationalization/Text.h"
#include "StructUtils/InstancedStruct.h"
#include "ItemDefinition.generated.h"

class UTexture2D;

/**
 * Defines how an inventory item is presented, ordered, and counted.
 * Add at most one fragment of each concrete type to supply item-specific behavior or details.
 */
UCLASS(MinimalAPI, NotBlueprintable, BlueprintType)
class UItemDefinition final : public UToroDataAsset
{
	GENERATED_BODY()

public:

	/** Base sort priority before fragment offsets are applied. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Item)
	int32 Priority = 0;

	/** Localized name shown in the inventory. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Item)
	FText DisplayName;

	/** Text shown in the item's inventory details. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Item, meta = (MultiLine = true))
	FToroText Description;

	/** Texture used to represent the item in the inventory. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Item)
	TSoftObjectPtr<UTexture2D> Icon;

	/** Maximum quantity of this item that one inventory can hold. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Item, meta = (ClampMin = 1, UIMin = 1))
	uint8 ItemLimit = 1;

	/** Sound to play when the item slot is selected from UI. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Item)
	TSoftObjectPtr<USoundBase> SlotSound;

	/** Optional features and presentation data attached to this item. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Fragments, meta = (ExcludeBaseStruct))
	TArray<TInstancedStruct<FItemFragment>> Fragments;

	/** Returns the base sort priority plus the offsets of all valid fragments. */
	[[nodiscard]] int32 GetPriority() const;

	/** Returns whether the item has a fragment of exactly the supplied type. A null type returns false. */
	[[nodiscard]] bool HasFragment(const UScriptStruct* Type) const;

	/**
	 * Returns a fragment of exactly the requested concrete type, or null if absent.
	 * The pointer refers to storage owned by this item definition asset.
	 * Use it only while the asset and fragment entry remain intact.
	 */
	template<typename T>
	[[nodiscard]] const T* GetFragment() const
	{
		static_assert(TModels<CStaticStructProvider, T>::Value,
			"T must be an unreal-reflected USTRUCT");

		static_assert(TIsDerivedFrom<T, FItemFragment>::Value,
			"T must derive from FItemFragment");

		static_assert(!std::is_same_v<T, FItemFragment>,
			"T must be a concrete type derived from FItemFragment");

		const UScriptStruct* StructType = T::StaticStruct();
		for (const TInstancedStruct<FItemFragment>& Fragment : Fragments)
		{
			if (Fragment.IsValid() && Fragment.GetScriptStruct() == StructType)
			{
				return Fragment.GetPtr<T>();
			}
		}

		return nullptr;
	}

#if WITH_EDITOR
private:
	virtual EDataValidationResult IsDataValid(FDataValidationContext& Context) const override;
#endif
};
