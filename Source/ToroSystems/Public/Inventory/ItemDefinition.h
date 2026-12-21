// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include <type_traits>
#include "ItemFragment.h"
#include "DataTypes/ToroText.h"
#include "DataAssets/ToroDataAsset.h"
#include "UObject/SoftObjectPtr.h"
#include "Concepts/StaticStructProvider.h"
#include "StructUtils/InstancedStruct.h"
#include "Templates/UnrealTypeTraits.h"
#include "ItemDefinition.generated.h"

class UTexture2D;

/**
 * Shared item data used by inventories to display, sort, and stack items.
 * Fragments add type-specific data such as readable text or equipment configuration.
 * In Details, duplicate fragment types are reset after the first occurrence.
 */
UCLASS(NotBlueprintable, BlueprintType)
class TOROSYSTEMS_API UItemDefinition final : public UToroDataAsset
{
	GENERATED_BODY()

public:

	/** Base sort priority. Lower effective priorities appear first in the inventory. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Item)
	float Priority = 0.0f;

	/** Localized name shown in the inventory. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Item)
	FText DisplayName;

	/** Localized description that may contain Toro rich-text markup. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Item)
	FToroText Description;

	/** Optional texture displayed for this item. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Item)
	TSoftObjectPtr<UTexture2D> Icon;

	/** Maximum quantity of this item that one inventory can hold. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Item, meta = (ClampMin = 1, UIMin = 1))
	uint8 ItemLimit = 1;

	/** Item-specific data, with at most one populated fragment of each exact struct type. */
	UPROPERTY(EditAnywhere, Category = Item, meta = (ExcludeBaseStruct))
	TArray<TInstancedStruct<FItemFragment>> Fragments;

	/** Returns the base priority with the offsets from all populated fragments applied. */
	float GetPriority() const;

	/** Returns whether a populated fragment has exactly the provided Type. A null type returns false. */
	bool HasFragment(const UScriptStruct* Type) const;

	/**
	 * Returns a borrowed pointer to the fragment of exact type T, or nullptr if absent.
	 * Reacquire the pointer after modifying Fragments.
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
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
	virtual EDataValidationResult IsDataValid(FDataValidationContext& Context) const override;
#endif
};
