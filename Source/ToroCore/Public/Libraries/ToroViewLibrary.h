// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Misc/Optional.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "ToroViewLibrary.generated.h"

/**
 * Utilities for querying player views and controlling cameras in C++ and Blueprints.
 * Gameplay queries and camera controls use the first player (index 0).
 */
UCLASS(MinimalAPI, NotBlueprintable, NotBlueprintType)
class UToroViewLibrary final : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	/**
	 * Tests whether the actor's bounds intersect the local player's view frustum.
	 * Returns false when the actor or local view is unavailable.
	 * @param bTestVisibility Also require the actor to have been rendered recently.
	 *        Render history can stay true briefly after the actor becomes occluded.
	 * @param RenderTolerance Render history window in seconds when bTestVisibility is enabled.
	 *        Unreal uses at least the current frame's delta time.
	 */
	UFUNCTION(BlueprintPure, Category = "Game|Player|View",
		meta = (WorldContext = ContextObject, DefaultToSelf = TestActor, AdvancedDisplay = "RenderTolerance"))
	[[nodiscard]] static TOROCORE_API bool IsActorInView(const UObject* ContextObject,
		const AActor* TestActor, bool bTestVisibility = false, float RenderTolerance = 0.05f);

	/** Returns the view transform on the game thread, or identity when no view is available. */
	UFUNCTION(BlueprintCallable, Category = "Game|Player|View", meta = (WorldContext = ContextObject))
	[[nodiscard]] static TOROCORE_API FTransform GetViewTransform(const UObject* ContextObject);

	/**
	 * Resolves the player camera transform on the game thread. Returns an unset value if the view is unavailable.
	 * For editor worlds, uses the active editor viewport when it belongs to the world.
	 * Repeated queries can reuse the resolved transform within the same frame.
	 */
	[[nodiscard]] static TOROCORE_API TOptional<FTransform> TryGetViewTransform(const UObject* ContextObject);
};
