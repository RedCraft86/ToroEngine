// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Kismet/BlueprintFunctionLibrary.h"
#include "ToroWorldLibrary.generated.h"

class UWorld;

/**
 * Utilities for resolving worlds and working with levels in C++ and Blueprints.
 */
UCLASS(MinimalAPI, NotBlueprintable, NotBlueprintType)
class UToroWorldLibrary final : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	/**
	 * Resolves the target's world on the game thread. Returns nullptr if no valid world is found.
	 * @param bFindPossible Fall back to the current play world or global world if the target has no valid world.
	 */
	UFUNCTION(BlueprintPure, Category = World, meta = (DefaultToSelf = Target))
	[[nodiscard]] static TOROCORE_API UWorld* GetWorldContext(const UObject* Target, bool bFindPossible = false);

	/**
	 * Requests travel to the current map. Travel requires a valid world context.
	 * @param bAbsolute Start with fresh travel options when true, or carry over existing options when false.
	 * @param Options Additional URL options, for example "listen" or "game=MyGameMode".
	 */
	UFUNCTION(BlueprintCallable, Category = World, meta = (WorldContext = ContextObject, AdvancedDisplay = "bAbsolute, Options"))
	static TOROCORE_API void ReloadLevel(const UObject* ContextObject, bool bAbsolute = true, const FString& Options = FString());

	/**
	 * Calls a named parameterless event on each matching Level Blueprint in the world's visible levels.
	 * Call on the game thread. An unset name, unresolved world, or absent event results in no call.
	 */
	UFUNCTION(BlueprintCallable, Category = World, meta = (WorldContext = ContextObject))
	static TOROCORE_API void CallRemoteEvent(const UObject* ContextObject, FName EventName);
};
