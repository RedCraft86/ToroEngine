// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UObject/Object.h"
// Fix: Include the definition of the weak instigator reference.
#include "UObject/WeakObjectPtrTemplates.h"
#include "GameConditionBase.generated.h"

/**
 * Base class for instanced conditions evaluated on demand.
 * The supplied instigator provides world context during each evaluation.
 */
UCLASS(Abstract, Blueprintable, BlueprintType, EditInlineNew, DefaultToInstanced, CollapseCategories)
class TOROSYSTEMS_API UGameConditionBase : public UObject
{
	GENERATED_BODY()

public:

	/** Evaluates the condition using the instigator's world context. Returns false if the instigator is invalid. */
	UFUNCTION(BlueprintPure, Category = Condition, meta = (DefaultToSelf = Instigator))
	[[nodiscard]] bool Passes(const UObject* Instigator);

	virtual UWorld* GetWorld() const override;

protected:

	/** Override to decide whether the condition passes. The default implementation returns true. */
	UFUNCTION(BlueprintNativeEvent)
	bool CheckCondition();
	virtual bool CheckCondition_Implementation();

	[[nodiscard]] const UObject* GetInstigator() const;

private:

	TWeakObjectPtr<const UObject> InstigatorObj;
};
