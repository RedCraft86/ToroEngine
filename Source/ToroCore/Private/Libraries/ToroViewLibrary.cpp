// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Libraries/ToroViewLibrary.h"
#include "Utilities/ToroUtilities.h"
#include "Kismet/GameplayStatics.h"
#include "Camera/PlayerCameraManager.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Actor.h"
#include "Engine/GameViewportClient.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "ConvexVolume.h"
#include "UnrealClient.h"
#include "SceneView.h"
#if WITH_EDITOR
#include "Editor.h"
#include "EditorViewportClient.h"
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
	const UWorld* World = ToroEngine::GetWorld(ContextObject);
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
