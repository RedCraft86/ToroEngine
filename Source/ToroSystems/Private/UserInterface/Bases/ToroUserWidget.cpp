// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserInterface/Bases/ToroUserWidget.h"

UToroUserWidget::UToroUserWidget()
	: bEnableFading(true)
	, FadeDuration(0.4f)
{
	bAutoActivate = true;
	bSupportsActivationFocus = false;
}

void UToroUserWidget::SetFadingEnabled(bool bEnabled)
{
	if (bEnableFading != bEnabled)
	{
		bEnableFading = bEnabled;
		if (!bEnableFading)
		{
			StopFading();
		}
	}
}

void UToroUserWidget::SetFadeDuration(float Duration)
{
	FadeDuration = FMath::IsFinite(Duration) ? FMath::Max(Duration, 0.1f) : 0.4f;
}

bool UToroUserWidget::IsFading() const
{
	return FadeTimeline.IsSet() && !FadeTimeline->IsDone();
}

void UToroUserWidget::RemoveFromParent()
{
	Super::RemoveFromParent();
	StopFading();
}

void UToroUserWidget::NativeOnActivated()
{
	Super::NativeOnActivated();
	if (bEnableFading)
	{
		PlayFading();
	}
}

void UToroUserWidget::NativeOnDeactivated()
{
	Super::NativeOnDeactivated();
	if (bEnableFading)
	{
		PlayFading();
	}
}

void UToroUserWidget::StopFading()
{
	if (IsFading())
	{
		FadeTimeline->Cancel();
	}
	FadeTimeline.Reset();

	if (PostFadeVisibility.IsSet())
	{
		const ESlateVisibility PostVis = PostFadeVisibility.GetValue();
		PostFadeVisibility.Reset();
		SetVisibility(PostVis);
	}

	if (!bEnableFading)
	{
		SetRenderOpacity(1.0f);
	}
}

UE5Coro::TCoroutine<> UToroUserWidget::PlayFading()
{
	if (IsFading())
	{
		FadeTimeline->Cancel();
		FadeTimeline.Reset();
	}

	const bool bActivated = IsActivated();
	const ESlateVisibility CurrentVisibility = GetVisibility();
	const bool bHasAutoVisibility = bActivated ? SetsVisibilityOnActivated() : SetsVisibilityOnDeactivated();
	if (PostFadeVisibility.IsSet() && (bHasAutoVisibility || CurrentVisibility != ESlateVisibility::HitTestInvisible))
	{
		PostFadeVisibility = CurrentVisibility;
	}

	const float CurrentOpacity = GetRenderOpacity();
	const float TargetOpacity = bActivated ? 1.0f : 0.0f;
	if (FMath::IsNearlyEqual(CurrentOpacity, TargetOpacity, 0.1f))
	{
		SetRenderOpacity(TargetOpacity);
		StopFading();
		co_return;
	}

	if (!PostFadeVisibility.IsSet())
	{
		PostFadeVisibility = CurrentVisibility;
	}

	const TWeakObjectPtr<UToroUserWidget> WeakThis(this);
	FadeTimeline.Emplace(UE5Coro::Latent::RealTimeline(this, CurrentOpacity, TargetOpacity, FadeDuration,
		[WeakThis](double Value)
		{
			if (WeakThis.IsValid())
			{
				WeakThis->SetRenderOpacity(Value);
			}
		})
	);

	const UE5Coro::TCoroutine<> Timeline = FadeTimeline.GetValue();
	SetVisibility(ESlateVisibility::HitTestInvisible);
	co_await Timeline;

	if (WeakThis.IsValid()
		&& WeakThis->FadeTimeline.IsSet()
		&& WeakThis->FadeTimeline.GetValue() == Timeline)
	{
		WeakThis->StopFading();
	}
}
