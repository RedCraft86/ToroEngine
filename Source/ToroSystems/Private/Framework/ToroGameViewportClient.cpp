// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Framework/ToroGameViewportClient.h"
#include "Utilities/ToroUtilities.h"
#include "Engine/World.h"
#include "Engine/Canvas.h"
#include "CanvasItem.h"

UToroGameViewportClient::UToroGameViewportClient(): ScreenFade(0.0f)
{
}

UToroGameViewportClient* UToroGameViewportClient::GetGameViewportClient(
	const UObject* ContextObject, TSubclassOf<UToroGameViewportClient> Class)
{
	const UWorld* World = ToroEngine::GetWorld(ContextObject);
	if (!IsValid(World))
	{
		return nullptr;
	}

	UToroGameViewportClient* FoundObj = Cast<UToroGameViewportClient>(World->GetGameViewport());
	if (!IsValid(FoundObj) || (IsValid(Class) && !FoundObj->IsA(Class)))
	{
		return nullptr;
	}

	return FoundObj;
}

void UToroGameViewportClient::SetScreenFade(float Target)
{
	if (FadeTimeline.IsSet() && !FadeTimeline->IsDone())
	{
		FadeTimeline->Cancel();
		FadeTimeline.Reset();
	}

	ScreenFade = FMath::IsFinite(Target) ? FMath::Clamp(Target, 0.0f, 1.0f) : 0.0f;
}

FVoidCoroutine UToroGameViewportClient::StartScreenFade(FLatentActionInfo, float Target, float Duration)
{
	co_await StartScreenFade(Target, Duration);
}

UE5Coro::TCoroutine<> UToroGameViewportClient::StartScreenFade(float Target, float Duration)
{
	if (!FMath::IsFinite(Target) || !FMath::IsFinite(Duration))
	{
		return UE5Coro::TCoroutine<>::CompletedCoroutine;
	}

	if (FadeTimeline.IsSet() && !FadeTimeline->IsDone())
	{
		FadeTimeline->Cancel();
		FadeTimeline.Reset();
	}

	Target = FMath::Clamp(Target, 0.0f, 1.0f);
	if (Duration <= UE_KINDA_SMALL_NUMBER || FMath::IsNearlyEqual(ScreenFade, Target))
	{
		ScreenFade = Target;
		return UE5Coro::TCoroutine<>::CompletedCoroutine;
	}

	FadeTimeline.Emplace(UE5Coro::Latent::RealTimeline(this, ScreenFade, Target, Duration,
		[WeakThis = TWeakObjectPtr(this)](double Value)
		{
			if (WeakThis.IsValid())
			{
				WeakThis->ScreenFade = Value;
			}
		})
	);

	return FadeTimeline.GetValue();
}

void UToroGameViewportClient::PostRender(UCanvas* Canvas)
{
	Super::PostRender(Canvas);
	if (ScreenFade > 0.01f)
	{
		FCanvasTileItem Tile(
		   FVector2D::ZeroVector,
		   FVector2D(Canvas->SizeX, Canvas->SizeY),
		   FLinearColor(0.0f, 0.0f, 0.0f, ScreenFade)
	   );
		Tile.BlendMode = SE_BLEND_Translucent;
		Canvas->DrawItem(Tile);
	}
}
