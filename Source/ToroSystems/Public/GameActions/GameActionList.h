// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UObject/Object.h"
#include "Templates/SubclassOf.h"
#include "GameActionList.generated.h"

class UWorld;
class UGameActionBase;

/**
 * An ordered list of instanced gameplay actions driven by its host.
 * Initialize actions with the host's world before ticking or triggering them.
 */
USTRUCT(BlueprintType)
struct TOROSYSTEMS_API FGameActionList final
{
	GENERATED_BODY()

private:
#if WITH_EDITOR
	friend class FGameActionListCustomization;
#endif

	/** Actions in execution order. Empty entries are skipped. */
	UPROPERTY(EditAnywhere, Category = Actions, Instanced)
	TArray<TObjectPtr<UGameActionBase>> Actions;

public:

	/** Gets the number of valid actions in this list. */
	int32 NumActions() const;

	/** Ticks each valid action with the host's tick delta in seconds. */
	void Tick(float DeltaTime) const;

	/** Triggers each valid action with the supplied instigator. */
	void Trigger(UObject* Instigator) const;

	/** Initializes the actions currently in the list with the supplied world. */
	void Initialize(UWorld& World) const;

	/** Visits valid actions in order until the callback returns false. Leave the array intact during traversal. */
	void ForEach(TFunctionRef<bool(UGameActionBase&)> Func) const;

	/**
	 * Creates and appends an action under the UObject that owns this list.
	 * Skips invalid owners and invalid, abstract, deprecated, or superseded classes.
	 * The host initializes the new action before use.
	 * @param Flags Additional object flags combined with flags propagated from the owner.
	 */
	void AddAction(UObject* Outer, const TSubclassOf<UGameActionBase>& Class, EObjectFlags Flags = RF_NoFlags);
};
