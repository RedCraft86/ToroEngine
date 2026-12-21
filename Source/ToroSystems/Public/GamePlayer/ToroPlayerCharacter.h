// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Actors/ToroCharacter.h"
#include "ToroPlayerCharacter.generated.h"

class UIdentityBehavior;
class USaveGameBehavior;
class UInventoryBehavior;

/**
 * Base player character for the ToroEngine framework.
 */
UCLASS(Blueprintable, BlueprintType)
class TOROSYSTEMS_API AToroPlayerCharacter : public AToroCharacter
{
	GENERATED_BODY()

public:

	AToroPlayerCharacter();

	/**
	 * Returns the possessed Toro player character, or nullptr if no matching character is available.
	 * @param Class Optional subclass filter. Leave unset to accept any Toro player character.
	 */
	UFUNCTION(BlueprintPure, Category = ToroEngine,
		meta = (WorldContext = ContextObject, DeterminesOutputType = Class))
	[[nodiscard]] static AToroPlayerCharacter* GetPlayerCharacter(
		const UObject* ContextObject, TSubclassOf<AToroPlayerCharacter> Class);

	/** Returns the possessed character as T, or nullptr if no compatible character is available. */
	template<typename T = AToroPlayerCharacter>
	[[nodiscard]] static T* Get(const UObject* Context)
	{
		static_assert(TIsDerivedFrom<T, AToroPlayerCharacter>::Value,
			"T must derive from AToroPlayerCharacter");
		return Cast<T>(GetPlayerCharacter(Context, T::StaticClass()));
	}

	[[nodiscard]] const UIdentityBehavior* GetIdentity() const
	{
		return Identity;
	}

	[[nodiscard]] USaveGameBehavior* GetSaveGame() const
	{
		return SaveGame;
	}

	[[nodiscard]] UInventoryBehavior* GetInventory() const
	{
		return Inventory;
	}

protected:

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = Subobjects)
	TObjectPtr<UIdentityBehavior> Identity;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = Subobjects)
	TObjectPtr<USaveGameBehavior> SaveGame;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = Subobjects)
	TObjectPtr<UInventoryBehavior> Inventory;
};
