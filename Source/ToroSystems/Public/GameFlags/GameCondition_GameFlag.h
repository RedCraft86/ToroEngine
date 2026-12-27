// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "GameFlagTypes.h"
#include "GameFlagSubsystem.h"
#include "GameplayTagContainer.h"
#include "DataTypes/CachedGetter.h"
#include "GameConditions/GameConditionBase.h"
#include "GameCondition_GameFlag.generated.h"

/**
 * Checks gameplay-tag flags in the game instance resolved from the instigator.
 * The condition fails if the flag subsystem is unavailable or no scopes are selected.
 */
UCLASS(MinimalAPI, NotBlueprintable, DisplayName = "Game Flag")
class UGameCondition_GameFlag final : public UGameConditionBase
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UGameCondition_GameFlag();

private:

	/** Rule for combining the presence checks. Defaults to requiring all listed flags. */
	UPROPERTY(EditAnywhere, Category = Settings)
	EGameFlagCheckType CheckType = EGameFlagCheckType::IncludeAll;

	/** Scopes to search. A flag is present if any selected scope holds it. */
	UPROPERTY(EditAnywhere, Category = Settings, meta = (Bitmask, BitmaskEnum = "/Script/ToroSystems.EGameFlagScope"))
	int32 CheckScope = UGameFlagSubsystem::AllFlagScopes;

	/** Flags to check. With scopes selected, an empty set passes IncludeAll and ExcludeAny. */
	UPROPERTY(EditAnywhere, Category = Settings)
	TSet<FGameplayTag> Flags;

	TCachedGetter<UGameFlagSubsystem> FlagSystem;

	virtual bool CheckCondition_Implementation() override;
};
