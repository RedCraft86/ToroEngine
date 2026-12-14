// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "DataTypes/ToroIdentity.h"
#include "Behaviors/ActorBehaviorBase.h"
#include "IdentityBehavior.generated.h"

/**
 * Gives an actor a persistent identity for systems such as save records.
 * Editor copies keep the group, clear the determinant, and get a fresh GUID.
 * Use distinct determinants for actors in the same group that need distinct deterministic save keys.
 */
UCLASS(MinimalAPI, NotBlueprintable, ClassGroup = (Behaviors), meta = (BlueprintSpawnableComponent))
class UIdentityBehavior final : public UActorBehaviorBase
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UIdentityBehavior();

	/** Returns the current identity, which needs a valid group and GUID to serve as a save key. */
	UFUNCTION(BlueprintPure, Category = Behavior)
	TOROSYSTEMS_API const FToroIdentity& GetIdentity() const;

	/** Assigns an explicit identity and clears the determinant. */
	UFUNCTION(BlueprintCallable, Category = Behavior)
	TOROSYSTEMS_API void SetIdentity(const FToroIdentity& InIdentity);

	/** Sets the determinant and rebuilds the GUID if the value changed. */
	UFUNCTION(BlueprintCallable, Category = Behavior)
	TOROSYSTEMS_API void SetDeterminant(const FString& InDeterminant);

	/** Derives the GUID from the trimmed determinant, or fills in a missing GUID when it is blank. */
	UFUNCTION(BlueprintCallable, Category = Behavior)
	TOROSYSTEMS_API void RebuildIdentity();

private:

	/** The actor's gameplay-tag group and persistent GUID. */
	UPROPERTY(EditAnywhere, Category = Settings)
	FToroIdentity Identity;

	/** Optional text used to derive a repeatable GUID. Surrounding whitespace is ignored. */
	UPROPERTY(EditAnywhere, Category = Settings)
	FString Determinant;

	virtual void OnConstruction() override;

#if WITH_EDITOR
	void RefreshCopiedIdentity();
	virtual void PostEditImport() override;
	virtual void PostDuplicate(EDuplicateMode::Type DuplicateMode) override;
#endif
};
