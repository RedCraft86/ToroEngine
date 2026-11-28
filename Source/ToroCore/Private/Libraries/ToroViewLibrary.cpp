// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Libraries/ToroViewLibrary.h"
#include "UObject/WeakObjectPtrTemplates.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Actor.h"
#include "Utilities/ToroLogging.h"
#include "Utilities/ToroUtilities.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/GameViewportClient.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "Misc/FrameValue.h"
#include "ConvexVolume.h"
#include "UnrealClient.h"
#include "SceneView.h"
#if WITH_EDITOR
#include "EditorViewportClient.h"
#include "Editor.h"
#endif

bool UToroViewLibrary::IsActorInView(const UObject* ContextObject,
	const AActor* TestActor, bool bTestVisibility, float RenderTolerance)
{
	if (!IsValid(TestActor))
	{
		return false;
	}

	const APlayerController* PC = UGameplayStatics::GetPlayerController(ContextObject, 0);
	const ULocalPlayer* LP = IsValid(PC) ? PC->GetLocalPlayer() : nullptr;
	if (!IsValid(LP) || !IsValid(LP->ViewportClient) || !LP->ViewportClient->Viewport)
	{
		return false;
	}

	FSceneViewProjectionData ProjData;
	if (!LP->GetProjectionData(LP->ViewportClient->Viewport, ProjData))
	{
		return false;
	}

	FConvexVolume Frustum;
	GetViewFrustumBounds(Frustum, ProjData.ComputeViewProjectionMatrix(), true);

	FVector Origin, Extent;
	TestActor->GetActorBounds(false, Origin, Extent, true);

	return Frustum.IntersectBox(Origin, Extent)
		&& (!bTestVisibility || TestActor->WasRecentlyRendered(RenderTolerance));
}

FTransform UToroViewLibrary::GetViewTransform(const UObject* ContextObject)
{
	return TryGetViewTransform(ContextObject).Get(FTransform::Identity);
}

TOptional<FTransform> UToroViewLibrary::TryGetViewTransform(const UObject* ContextObject)
{
	const UWorld* World = ToroUtilities::GetWorld(ContextObject);
	if (!IsValid(World))
	{
		return {};
	}

#if WITH_EDITOR
	if (World->WorldType == EWorldType::Editor)
	{
		const FViewport* Viewport = GEditor ? GEditor->GetActiveViewport() : nullptr;
		if (const FViewportClient* ActiveClient = Viewport ? Viewport->GetClient() : nullptr)
		{
			static TFrameValue<FTransform> CachedEditorTransform;
			static TWeakObjectPtr<const UWorld> CachedEditorWorld;
			static const FViewportClient* CachedEditorClient = nullptr;
			if (CachedEditorTransform.IsSet()
				&& CachedEditorWorld.Get() == World
				&& CachedEditorClient == ActiveClient)
			{
				return CachedEditorTransform.GetValue();
			}

			for (const FEditorViewportClient* EditorClient : GEditor->GetAllViewportClients())
			{
				if (EditorClient && EditorClient == ActiveClient && EditorClient->GetWorld() == World)
				{
					CachedEditorWorld = World;
					CachedEditorClient = ActiveClient;
					CachedEditorTransform = FTransform(
						EditorClient->GetViewRotation(),
						EditorClient->GetViewLocation(),
						FVector::OneVector
					);
					return CachedEditorTransform.GetValue();
				}
			}
		}
		return {};
	}
#endif

	if (!World->IsGameWorld())
	{
		return {};
	}

	static TFrameValue<FTransform> CachedGameTransform;
	static TWeakObjectPtr<const UWorld> CachedGameWorld;
	if (CachedGameTransform.IsSet() && CachedGameWorld.Get() == World)
	{
		return CachedGameTransform.GetValue();
	}

	const APlayerCameraManager* PCM = UGameplayStatics::GetPlayerCameraManager(World, 0);
	if (IsValid(PCM))
	{
		CachedGameWorld = World;
		CachedGameTransform = FTransform(
			PCM->GetCameraRotation(),
			PCM->GetCameraLocation(),
			FVector::OneVector
		);
		return CachedGameTransform.GetValue();
	}

	return {};
}

bool UToroViewLibrary::StopCameraFade(const UObject* ContextObject)
{
	APlayerCameraManager* PCM = UGameplayStatics::GetPlayerCameraManager(ContextObject, 0);
	if (IsValid(PCM))
	{
		PCM->StopCameraFade();
		return true;
	}
	return false;
}

bool UToroViewLibrary::SetCameraFade(const UObject* ContextObject,
	FLinearColor Color, float Alpha, bool bFadeAudio)
{
	APlayerCameraManager* PCM = UGameplayStatics::GetPlayerCameraManager(ContextObject, 0);
	if (IsValid(PCM))
	{
		PCM->SetManualCameraFade(Alpha, Color, bFadeAudio);
		return true;
	}
	return false;
}

bool UToroViewLibrary::StartCameraFade(const UObject* ContextObject, FLinearColor Color,
	float Duration, float FromAlpha, float ToAlpha, bool bFadeAudio, bool bHoldAtEnd)
{
	if (FMath::IsFinite(Duration))
	{
		const float AdjustedDuration = FMath::Max(Duration, 0.0f);
		APlayerCameraManager* PCM = UGameplayStatics::GetPlayerCameraManager(ContextObject, 0);
		if (IsValid(PCM))
		{
			if (AdjustedDuration > 0.0f)
			{
				PCM->StartCameraFade(FromAlpha, ToAlpha, AdjustedDuration, Color, bFadeAudio, bHoldAtEnd);
			}
			else if (bHoldAtEnd)
			{
				PCM->SetManualCameraFade(ToAlpha, Color, bFadeAudio);
			}
			else
			{
				PCM->StopCameraFade();
			}
			return true;
		}
	}
	else
	{
		TORO_LOG(Error, TEXT("Duration must be finite."));
	}

	return false;
}

AActor* UToroViewLibrary::GetPlayerViewTarget(const UObject* ContextObject)
{
	const APlayerController* PC = UGameplayStatics::GetPlayerController(ContextObject, 0);
	return IsValid(PC) ? PC->GetViewTarget() : nullptr;
}

bool UToroViewLibrary::SetPlayerViewTarget(const UObject* ContextObject, AActor* NewTarget)
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(ContextObject, 0);
	if (IsValid(PC))
	{
		PC->SetViewTarget(NewTarget);
		return true;
	}
	return false;
}

bool UToroViewLibrary::BlendPlayerViewTarget(const UObject* ContextObject, AActor* NewTarget,
	float Duration, EViewTargetBlendFunction BlendFunc, float BlendExp, bool bLockOutgoing)
{
	if (FMath::IsFinite(Duration))
	{
		const float AdjustedDuration = FMath::Max(Duration, 0.0f);
		APlayerController* PC = UGameplayStatics::GetPlayerController(ContextObject, 0);
		if (IsValid(PC))
		{
			PC->SetViewTargetWithBlend(NewTarget, AdjustedDuration, BlendFunc, BlendExp, bLockOutgoing);
			return true;
		}
	}
	else
	{
		TORO_LOG(Error, TEXT("Duration must be finite."));
	}

	return false;
}
