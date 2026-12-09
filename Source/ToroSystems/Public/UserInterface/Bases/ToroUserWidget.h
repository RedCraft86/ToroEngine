// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UE5Coro.h"
#include "Misc/Optional.h"
#include "CommonActivatableWidget.h"
#include "ToroUserWidget.generated.h"

/**
 * Base activatable widget for ToroEngine UI.
 * Supports fading on activation and deactivation.
 */
UCLASS(Abstract, MinimalAPI, Blueprintable, BlueprintType, NotPlaceable)
class UToroUserWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UToroUserWidget();

	/** Enables activation fades. Disabling them stops playback, restores visibility, and resets opacity to 1. */
	UFUNCTION(BlueprintCallable, Category = UserWidget)
	TOROSYSTEMS_API void SetFadingEnabled(bool bEnabled);

	/** Returns whether activation and deactivation can start a fade. */
	UFUNCTION(BlueprintCallable, Category = UserWidget)
	[[nodiscard]] bool IsFadingEnabled() const
	{
		return bEnableFading;
	}

	/**
	 * Sets the duration of future fades in real-time seconds.
	 * Clamps to at least 0.1 and uses 0.4 for non-finite values.
	 */
	UFUNCTION(BlueprintCallable, Category = UserWidget)
	TOROSYSTEMS_API void SetFadeDuration(float Duration);

	/** Returns the configured duration of a fade in real-time seconds. */
	UFUNCTION(BlueprintCallable, Category = UserWidget)
	[[nodiscard]] float GetFadeDuration() const
	{
		return FadeDuration;
	}

	/** Returns whether a fade is playing. The widget and its children are excluded from hit testing during playback. */
	UFUNCTION(BlueprintPure, Category = UserWidget)
	[[nodiscard]] TOROSYSTEMS_API bool IsFading() const;

	TOROSYSTEMS_API virtual void RemoveFromParent() override;

protected:

	/** Enables opacity fades on activation and deactivation. */
	UPROPERTY(EditAnywhere, Category = "Activation|Fading", meta = (InlineEditConditionToggle))
	bool bEnableFading = true;

	/** Duration of each fade in real-time seconds. */
	UPROPERTY(EditAnywhere, Category = "Activation|Fading",
		meta = (EditCondition = "bEnableFading", ClampMin = 0.1f, UIMin = 0.1f))
	float FadeDuration = 0.4f;

	TOROSYSTEMS_API virtual void NativeOnActivated() override;
	TOROSYSTEMS_API virtual void NativeOnDeactivated() override;

private:

	TOptional<UE5Coro::TCoroutine<>> FadeTimeline;
	TOptional<ESlateVisibility> PostFadeVisibility;

	void StopFading();
	UE5Coro::TCoroutine<> PlayFading();
};

