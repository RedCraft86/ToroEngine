// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "GameplayTagContainer.h"
#include "DataAssets/ToroDatabase.h"
#include "Subsystems/WorldSubsystem.h"
#include "ToroDatabaseSubsystem.generated.h"

/**
 * Looks up database entries by gameplay tag and keeps matched databases loaded per world.
 * A lookup refreshes the matching database's idle timeout. World teardown releases the cache.
 */
UCLASS(MinimalAPI, NotBlueprintable, BlueprintType)
class UToroDatabaseSubsystem final : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:

	/** Returns the database subsystem for Context's world, or nullptr if unavailable. */
	[[nodiscard]] static TOROCORE_API UToroDatabaseSubsystem* Get(const UObject* Context);

	/**
	 * Borrows a payload of type T for Key, or returns nullptr for a missing key or incompatible type.
	 * A cache miss can load configured assets synchronously. Copy the value if it must outlive
	 * the database's cache residency or an edit to its entries.
	 */
	template<typename T>
	[[nodiscard]] const T* GetData(const FGameplayTag& Key)
	{
		static_assert(TModels<CStaticStructProvider, T>::Value,
			"T must be an unreal-reflected USTRUCT");

		static_assert(TIsDerivedFrom<T, FToroDatabaseEntry>::Value,
			"T must derive from FToroDatabaseEntry");

		const FInstancedStruct& FoundValue = GetInternal(Key);
		return FoundValue.IsValid() ? FoundValue.GetPtr<T>() : nullptr;
	}

	/**
	 * Looks up Key through the database subsystem for Context's world.
	 * Returns nullptr if the subsystem is unavailable or the payload is missing or incompatible.
	 * The returned pointer follows the same borrowing rules as the instance overload.
	 */
	template<typename T>
	[[nodiscard]] static const T* GetData(const UObject* Context, const FGameplayTag& Key)
	{
		UToroDatabaseSubsystem* Subsystem = Get(Context);
		return IsValid(Subsystem) ? Subsystem->GetData<T>(Key) : nullptr;
	}

private:

	UPROPERTY(Transient)
	TMap<TObjectPtr<const UToroDatabase>, float> DatabaseCache;

	TOROCORE_API const FInstancedStruct& GetInternal(const FGameplayTag& Key);

	virtual void Tick(float DeltaTime) override;
	virtual bool IsTickable() const override;
	virtual bool IsTickableWhenPaused() const override;

	virtual void Deinitialize() override;
	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;

	virtual TStatId GetStatId() const override
	{
		RETURN_QUICK_DECLARE_CYCLE_STAT(UToroDatabaseSubsystem, STATGROUP_Tickables);
	}
};
