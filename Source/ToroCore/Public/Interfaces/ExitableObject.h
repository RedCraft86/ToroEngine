// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UObject/Interface.h"
#include "ExitableObject.generated.h"

/**
 * Reflected interface for objects that can respond to exit requests.
 */
UINTERFACE(MinimalAPI)
class UExitableObject : public UInterface
{
	GENERATED_BODY()
};

/**
 * Lets callers request an exit and ask whether the target accepted it.
 * The implementation decides what exiting means and whether to allow the request.
 */
class TOROCORE_API IExitableObject
{
	GENERATED_BODY()

protected:

	/** Handles an exit request from Requester. Returns true if the request is accepted. */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Exit)
	bool RequestExit(const UObject* Requester);

public:

	/** Forwards the exit request and returns the target's response. Returns false if the target is invalid. */
	static bool RequestExit(UObject* Target, const UObject* Requester);
};
