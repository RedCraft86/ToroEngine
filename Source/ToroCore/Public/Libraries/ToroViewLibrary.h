// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Misc/Optional.h"
#include "Camera/PlayerCameraManager.h"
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

	/** Clears the player's camera fade. Returns false if the player has no camera manager. */
	UFUNCTION(BlueprintCallable, Category = "Game|Player|View", meta = (WorldContext = ContextObject))
	static TOROCORE_API bool StopCameraFade(const UObject* ContextObject);

	/**
	 * Applies a fixed fade, with Alpha from 0 (clear) to 1 (opaque).
	 * Returns false if the player has no camera manager.
	 */
	UFUNCTION(BlueprintCallable, Category = "Game|Player|View", meta = (WorldContext = ContextObject))
	static TOROCORE_API bool SetCameraFade(const UObject* ContextObject, FLinearColor Color = FLinearColor::Black,
		float Alpha = 1.0f, bool bFadeAudio = true);

	/**
	 * Animates fade opacity from FromAlpha to ToAlpha. Returns false for nonfinite duration or missing camera manager.
	 * @param Duration Fade time in seconds. Zero or negative values apply the end state immediately.
	 * @param bHoldAtEnd Keep the final opacity instead of clearing the fade when it completes.
	 */
	UFUNCTION(BlueprintCallable, Category = "Game|Player|View",
		meta = (WorldContext = ContextObject, AdvancedDisplay = "bFadeAudio, bHoldAtEnd"))
	static TOROCORE_API bool StartCameraFade(const UObject* ContextObject, FLinearColor Color = FLinearColor::Black,
		float Duration = 1.0f, float FromAlpha = 0.0f, float ToAlpha = 1.0f,
		bool bFadeAudio = true, bool bHoldAtEnd = true);

	/** Returns the player's current view target, or nullptr if unavailable. */
	UFUNCTION(BlueprintCallable, Category = "Game|Player|View", meta = (WorldContext = ContextObject))
	[[nodiscard]] static TOROCORE_API AActor* GetPlayerViewTarget(const UObject* ContextObject);

	/** Requests an immediate switch to NewTarget. Returns false if the player controller is unavailable. */
	UFUNCTION(BlueprintCallable, Category = "Game|Player|View",
		meta = (WorldContext = ContextObject, DefaultToSelf = NewTarget))
	static TOROCORE_API bool SetPlayerViewTarget(const UObject* ContextObject, AActor* NewTarget);

	/**
	 * Requests a blend to NewTarget. Returns false for a nonfinite duration or missing player controller.
	 * @param Duration Blend time in seconds. Zero or negative values switch immediately.
	 * @param BlendExp Curve exponent for blend functions that use it.
	 * @param bLockOutgoing Hold the outgoing view at its last position for the duration of the blend.
	 */
	UFUNCTION(BlueprintCallable, Category = "Game|Player|View", meta = (WorldContext = ContextObject,
		DefaultToSelf = NewTarget, AdvancedDisplay = "BlendFunc, BlendExp, bLockOutgoing"))
	static TOROCORE_API bool BlendPlayerViewTarget(const UObject* ContextObject, AActor* NewTarget,
		float Duration = 1.0f, EViewTargetBlendFunction BlendFunc = VTBlend_Linear,
		float BlendExp = 0.0f, bool bLockOutgoing = false);
};
