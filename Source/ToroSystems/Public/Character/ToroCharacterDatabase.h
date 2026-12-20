// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "DataTypes/ToroText.h"
#include "DataAssets/ToroDatabase.h"
#include "ToroCharacterDatabase.generated.h"

/** Classifies a character as an ally or enemy. */
UENUM(BlueprintType)
enum class EToroCharacterType : uint8
{
	Ally,
	Enemy
};

/**
 * Display information for a character identified by a gameplay tag.
 */
USTRUCT(BlueprintType)
struct TOROSYSTEMS_API FToroCharacterEntry final : public FToroDatabaseEntry
{
	GENERATED_BODY()

	/** Whether this character is an ally or an enemy. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Character)
	EToroCharacterType Type = EToroCharacterType::Ally;

	/** Player-facing name used for speaker labels and other UI. Required for a valid entry. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Character)
	FText DisplayName;

	/** Optional short label describing the character's role. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Character)
	FText Role;

	/** Optional longer description of the character. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Character)
	FToroText Description;

	/**
	 * Looks up a character by gameplay tag in Context's world.
	 * Returns nullptr if the subsystem is unavailable or the key has no character entry.
	 * Copy the entry if it must outlive the database's cache residency or an edit to its entries.
	 */
	static const FToroCharacterEntry* Get(const UObject* Context, const FGameplayTag& Key);

	virtual bool IsValid() const override;
};

/**
 * Stores character entries keyed by gameplay tags under the Character tag.
 */
UCLASS(MinimalAPI, NotBlueprintable, BlueprintType)
class UToroCharacterDatabase final : public UToroDatabase
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UToroCharacterDatabase();
};
