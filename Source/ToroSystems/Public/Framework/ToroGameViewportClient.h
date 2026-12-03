// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UE5Coro.h"
#include "Misc/Optional.h"
#include "CommonGameViewportClient.h"
#include "Engine/LatentActionManager.h"
#include "ToroGameViewportClient.generated.h"

/**
 * Game viewport client for the ToroEngine framework.
 */
UCLASS(MinimalAPI, Blueprintable, BlueprintType)
class UToroGameViewportClient : public UCommonGameViewportClient
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UToroGameViewportClient();

	/**
	 * Returns the context's Toro viewport client, or nullptr if none matches.
	 * @param Class Optional subclass filter. Leave unset to accept any Toro viewport client.
	 */
	UFUNCTION(BlueprintPure, Category = ToroEngine,
		meta = (WorldContext = ContextObject, DeterminesOutputType = Class))
	[[nodiscard]] static TOROSYSTEMS_API UToroGameViewportClient* GetGameViewportClient(
		const UObject* ContextObject, TSubclassOf<UToroGameViewportClient> Class);

	/** Returns the context's viewport client as T, or nullptr if no compatible client exists. */
	template<typename T = UToroGameViewportClient>
	[[nodiscard]] static T* Get(const UObject* Context)
	{
		static_assert(TIsDerivedFrom<T, UToroGameViewportClient>::Value,
			"T must derive from UToroGameViewportClient");
		return Cast<T>(GetGameViewportClient(Context, T::StaticClass()));
	}

	/**
	 * Cancels the active fade and sets the fullscreen black overlay's opacity immediately.
	 * Clamps finite values to [0, 1]. Non-finite values clear the overlay.
	 * The overlay is drawn only above 0.01 opacity.
	 */
	UFUNCTION(BlueprintCallable, Category = GameViewport)
	TOROSYSTEMS_API void SetScreenFade(float Target);

	/**
	 * Starts a fade and continues the Blueprint execution when it ends, including after cancellation.
	 * Re-entering the same pending latent node is ignored.
	 * A completed fade holds its target opacity. The overlay is drawn only above 0.01 opacity.
	 * @param Target Final opacity from 0 (transparent) to 1 (black).
	 * @param Duration Real-time seconds. Near-zero or negative durations apply the target immediately.
	 */
	UFUNCTION(BlueprintCallable, Category = GameViewport, meta = (Latent, LatentInfo = LatentInfo))
	TOROSYSTEMS_API FVoidCoroutine StartScreenFade(FLatentActionInfo LatentInfo, float Target, float Duration = 0.5f);

	/**
	 * Replaces the active fade and starts from the current opacity. Non-finite inputs leave the current fade as is.
	 * A completed fade holds its target opacity. The overlay is drawn only above 0.01 opacity.
	 * @param Target Final opacity, clamped from 0 (transparent) to 1 (black).
	 * @param Duration Real-time seconds. Near-zero or negative durations apply the target immediately.
	 * @return Awaiting resumes when playback ends, including after cancellation. Canceling keeps the current opacity.
	 */
	TOROSYSTEMS_API UE5Coro::TCoroutine<> StartScreenFade(float Target, float Duration = 0.5f);

protected:

	float ScreenFade;
	TOptional<UE5Coro::TCoroutine<>> FadeTimeline;

	virtual TOROSYSTEMS_API void PostRender(UCanvas* Canvas) override;
};
