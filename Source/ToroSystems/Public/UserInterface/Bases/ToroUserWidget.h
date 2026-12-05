// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UE5Coro.h"
#include "Misc/Optional.h"
#include "CommonActivatableWidget.h"
#include "ToroUserWidget.generated.h"

UCLASS(Abstract, MinimalAPI, Blueprintable, BlueprintType, NotPlaceable)
class UToroUserWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:

	UToroUserWidget();

	UFUNCTION(BlueprintCallable, Category = UserWidget)
	TOROSYSTEMS_API void SetFadingEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = UserWidget)
	[[nodiscard]] bool IsFadingEnabled() const
	{
		return bEnableFading;
	}

	UFUNCTION(BlueprintCallable, Category = UserWidget)
	TOROSYSTEMS_API void SetFadeDuration(float Duration);

	UFUNCTION(BlueprintCallable, Category = UserWidget)
	[[nodiscard]] float GetFadeDuration() const
	{
		return FadeDuration;
	}

	UFUNCTION(BlueprintPure, Category = UserWidget)
	[[nodiscard]] TOROSYSTEMS_API bool IsFading() const;

	TOROSYSTEMS_API virtual void RemoveFromParent() override;

protected:

	UPROPERTY(EditAnywhere, Category = "Activation|Fading", meta = (InlineEditConditionToggle))
	bool bEnableFading;

	UPROPERTY(EditAnywhere, Category = "Activation|Fading",
		meta = (EditCondition = "bEnableFading", ClampMin = 0.1f, UIMin = 0.1f))
	float FadeDuration;

	TOROSYSTEMS_API virtual void NativeOnActivated() override;
	TOROSYSTEMS_API virtual void NativeOnDeactivated() override;

private:

	TOptional<UE5Coro::TCoroutine<>> FadeTimeline;
	TOptional<ESlateVisibility> PostFadeVisibility;

	void StopFading();
	UE5Coro::TCoroutine<> PlayFading();
};

