// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "DataTypes/ToroText.h"
#include "UObject/SoftObjectPtr.h"
#include "DataAssets/ToroDatabase.h"
#include "TutorialDatabase.generated.h"

class UTexture2D;

/**
 * Display content for a tutorial identified by a gameplay tag.
 * A valid entry has a nonblank display name and either an image reference or a nonblank description.
 */
USTRUCT(BlueprintType)
struct TOROSYSTEMS_API FTutorialEntry final : public FToroDatabaseEntry
{
	GENERATED_BODY()

	/** Title displayed for the tutorial. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Tutorial)
	FText DisplayName;

	/** Optional image displayed with the tutorial. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Tutorial)
	TSoftObjectPtr<UTexture2D> Image;

	/** Rich-text instructions displayed for the tutorial. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Tutorial)
	FToroText Description;

	/** Finds the tutorial for the supplied gameplay tag, or returns null if unavailable. */
	static const FTutorialEntry* Get(const UObject* Context, const FGameplayTag& Key);

	virtual bool IsValid() const override;
};

/**
 * Stores tutorial entries keyed by tags in the tutorial namespace.
 */
UCLASS(MinimalAPI, NotBlueprintable, BlueprintType)
class UTutorialDatabase final : public UToroDatabase
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UTutorialDatabase();
};
