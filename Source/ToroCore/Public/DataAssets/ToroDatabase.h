// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "ToroDataAsset.h"
#include "GameplayTagContainer.h"
#include "StructUtils/InstancedStruct.h"
#include "ToroDatabase.generated.h"

/**
 * Base type for payloads stored in a Toro database.
 */
USTRUCT(BlueprintInternalUseOnly, meta = (Hidden))
struct TOROCORE_API FToroDatabaseEntry
{
	GENERATED_BODY()

	virtual ~FToroDatabaseEntry() = default;

	/** Reports whether the payload passes editor validation. Override to accept valid payloads. */
	virtual bool IsValid() const
	{
		return false;
	}
};

/**
 * Stores typed entries under a gameplay tag hierarchy.
 * Concrete subclasses configure the root tag and the base entry type.
 */
UCLASS(MinimalAPI, Abstract, NotBlueprintable, BlueprintType, PrioritizeCategories = (Asset))
class UToroDatabase : public UToroDataAsset
{
	GENERATED_BODY()

#if WITH_EDITOR
	friend class FToroDatabaseCustomization;
#endif
public:

	/** Empty lookup result with no struct type or payload. */
	inline static const FInstancedStruct EmptyValue{};

	/** Returns the parent tag for database keys. */
	UFUNCTION(BlueprintPure, Category = Database)
	[[nodiscard]] const FGameplayTag& GetRootTag() const
	{
		return RootTag;
	}

	/** Returns the base entry type, or nullptr if unset. */
	UFUNCTION(BlueprintPure, Category = Database)
	[[nodiscard]] const UScriptStruct* GetRootStruct() const
	{
		return RootStruct;
	}

	/** Returns all stored entries, including any that fail validation. */
	UFUNCTION(BlueprintPure, Category = Database)
	[[nodiscard]] const TMap<FGameplayTag, FInstancedStruct>& GetEntries() const
	{
		return Entries;
	}

	/** Checks the root tag and entry type, reporting invalid configuration via ensures. */
	UFUNCTION(BlueprintPure, Category = Database)
	TOROCORE_API bool IsValidDatabase() const;

	/**
	 * Returns whether Key is a strict descendant of the root tag.
	 * For example, <c>Quest.WalkForward</c> is valid under <c>Quest</c>, while <c>Quest</c> itself is excluded.
	 */
	UFUNCTION(BlueprintPure, Category = Database)
	TOROCORE_API bool IsValidKey(FGameplayTag Key) const;

	/** Returns whether a valid key is stored, regardless of its payload. */
	UFUNCTION(BlueprintPure, Category = Database)
	TOROCORE_API bool DoesKeyExist(FGameplayTag Key) const;

	/**
	 * Returns the entry for a valid key, or EmptyValue if the
	 * configuration or stored type is invalid or the entry is missing.
	 * Use the returned reference before editing the entries or releasing the database.
	 */
	UFUNCTION(BlueprintPure, Category = Database)
	TOROCORE_API const FInstancedStruct& GetValue(FGameplayTag Key) const;

	/**
	 * Borrows a typed payload until the entries change or the database is destroyed.
	 * Returns nullptr if missing or incompatible.
	 */
	template<typename T>
	const T* Get(const FGameplayTag& Key) const
	{
		static_assert(TModels<CStaticStructProvider, T>::Value,
			"T must be an unreal-reflected USTRUCT");

		static_assert(TIsDerivedFrom<T, FToroDatabaseEntry>::Value,
			"T must derive from FToroDatabaseEntry");

		static_assert(!std::is_same_v<T, FToroDatabaseEntry>,
			"T must be a concrete type derived from FToroDatabaseEntry");

		const FInstancedStruct& FoundValue = GetValue(Key);
		return FoundValue.IsValid() ? FoundValue.GetPtr<T>() : nullptr;
	}

protected:

	/** Parent gameplay tag for database keys. */
	UPROPERTY(VisibleAnywhere, Category = Asset, meta = (DisplayPriority = 0))
	FGameplayTag RootTag = FGameplayTag::EmptyTag;

	/** Base struct type for entry payloads. Derived structs are allowed. */
	UPROPERTY(VisibleAnywhere, Category = Asset, meta = (DisplayPriority = 0))
	TObjectPtr<const UScriptStruct> RootStruct = nullptr;

	/** Editable payloads indexed by descendant tags of RootTag. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Data,
		NoClear, TextExportTransient, meta = (ForceInlineRow, ShowTreeView))
	TMap<FGameplayTag, FInstancedStruct> Entries = {};

	/** Configures the root tag and entry type, typically from the subclass constructor. Invalid input clears both. */
	TOROCORE_API void InitDatabase(const FGameplayTag& TagType, const UScriptStruct* StructType);

#if WITH_EDITOR
	TOROCORE_API virtual EDataValidationResult IsDataValid(FDataValidationContext& Context) const override;
	TOROCORE_API virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif
};
