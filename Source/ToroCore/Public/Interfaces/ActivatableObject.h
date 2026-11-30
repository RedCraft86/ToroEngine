// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UObject/Interface.h"
#include "ActivatableObject.generated.h"

/**
 * Reflected interface for objects that expose an active state to C++ and Blueprints.
 */
UINTERFACE(MinimalAPI)
class UActivatableObject : public UInterface
{
	GENERATED_BODY()
};

/**
 * Lets callers query or request changes to an object's active state.
 * The implementation defines what activation means for the object.
 */
class TOROCORE_API IActivatableObject
{
	GENERATED_BODY()

protected:

	/** Reports whether the implementing object is active. */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Activation)
	bool GetActiveState() const;

	/** Handles a request to activate or deactivate the implementing object. */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Activation)
	void SetActiveState(bool bNewState);

public:

	/** Queries the target's state. Valid objects without the interface count as active. */
	static bool GetActiveState(const UObject* Target);

	/** Requests a state change on a valid target that implements the interface. Other targets are ignored. */
	static void SetActiveState(UObject* Target, bool bNewState);
};
