// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "GameFlagTypes.h"
#include "GameFlagSubsystem.h"
#include "GameplayTagContainer.h"
#include "UObject/SoftObjectPtr.h"
#include "DataTypes/CachedGetter.h"
#include "GameActions/GameActionBase.h"
#include "GameAction_GameFlag.generated.h"

class AActor;

/** Operation applied to the configured flag. */
UENUM(BlueprintInternalUseOnly)
enum class EGameActionFlagOperation : uint8
{
	/** Adds the flag or registers a Session request for the owner. */
	Add,

	/** Removes the flag or releases the owner's Session request. */
	Clear
};

/**
 * Sets or clears a gameplay-tag flag when triggered.
 * Session flags are owned by the instigator or an explicitly configured actor.
 */
UCLASS(MinimalAPI, NotBlueprintable, DisplayName = "Game Flag")
class UGameAction_GameFlag final : public UGameActionBase
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UGameAction_GameFlag();

private:

	/** Gameplay tag to set or clear. */
	UPROPERTY(EditAnywhere, Category = Settings)
	FGameplayTag Flag;

	/** Scope where the flag is set or cleared. */
	UPROPERTY(EditAnywhere, Category = Settings)
	EGameFlagScope Scope = EGameFlagScope::Session;

	/** Whether to set or clear the flag. */
	UPROPERTY(EditAnywhere, Category = Settings)
	EGameActionFlagOperation Operation = EGameActionFlagOperation::Add;

	/**
	 * Session flag owner override. An unset reference uses the action's instigator.
	 * If a configured actor cannot be resolved, the action skips the flag change.
	 */
	UPROPERTY(EditAnywhere, Category = Settings)
	TSoftObjectPtr<AActor> OptionalInstigator;

	TCachedGetter<UGameFlagSubsystem> FlagSystem;

	virtual void Trigger(UObject* Instigator) override;
};
