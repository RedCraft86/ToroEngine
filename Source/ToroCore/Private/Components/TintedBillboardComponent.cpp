// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Components/TintedBillboardComponent.h"
#include "PrimitiveViewRelevance.h"
#include "PrimitiveDrawingUtils.h"
#include "PrimitiveSceneProxy.h"
#include "MeshElementCollector.h"
#include "TextureResource.h"
#include "Engine/Texture2D.h"
#include "Engine/Engine.h"
#include "SceneView.h"
#if WITH_EDITOR || WITH_EDITORONLY_DATA
#include "GameFramework/Actor.h"
#endif

namespace {
	class FTintedSpriteSceneProxy final : public FPrimitiveSceneProxy
	{
	public:

		FTintedSpriteSceneProxy(const UBillboardComponent* InComp, float InScale, FLinearColor InColor)
			: FPrimitiveSceneProxy(InComp)
			, Origin(InComp->GetComponentLocation())
			, ScreenSize(InComp->ScreenSize)
			, Texture(InComp->Sprite)
			, Scale(InComp->GetComponentTransform().GetMaximumAxisScale() * InScale * 0.25f)
			, U(InComp->U)
			, V(InComp->V)
			, ComponentUL(InComp->Sprite ? InComp->UL : 0.0f)
			, ComponentVL(InComp->Sprite ? InComp->VL : 0.0f)
			, OpacityMaskRefVal(InComp->OpacityMaskRefVal)
			, Color(InColor)
			, bIsScreenSizeScaled(InComp->bIsScreenSizeScaled)
#if WITH_EDITORONLY_DATA
			, EditorScale(InComp->EditorScale)
#endif
		{
			bWillEverBeLit = false;

#if WITH_EDITOR
			if (GIsEditor)
			{
				SpriteCategoryIdx = GEngine->GetSpriteCategoryIndex(InComp->SpriteInfo.Category);
			}
#endif
#if WITH_EDITORONLY_DATA
			if (const AActor* Owner = InComp->GetOwner())
			{
				bIsActorLocked = InComp->bShowLockedLocation && Owner->IsLockLocation();
			}
#endif
		}

		//~ Begin FPrimitiveSceneProxy Interface
		virtual void OnTransformChanged(FRHICommandListBase& RHICmdList) override
		{
			Origin = GetLocalToWorld().GetOrigin();
		}

		virtual FPrimitiveViewRelevance GetViewRelevance(const FSceneView* View) const override
		{
			bool bVisible = View->Family->EngineShowFlags.BillboardSprites;

#if WITH_EDITOR
			if (GIsEditor && bVisible && View->SpriteCategoryVisibility.IsValidIndex(SpriteCategoryIdx))
			{
				bVisible = View->SpriteCategoryVisibility[SpriteCategoryIdx];
			}
#endif

			FPrimitiveViewRelevance Result;
			Result.bDrawRelevance = bVisible && IsShown(View);
			Result.bOpaque = true;
			Result.bDynamicRelevance = true;
			Result.bShadowRelevance = IsShadowCast(View);
			Result.bEditorPrimitiveRelevance = UseEditorCompositing(View);
			return Result;
		}

		virtual void GetDynamicMeshElements(const TArray<const FSceneView*>& Views, const FSceneViewFamily&,
			uint32 VisibilityMap, FMeshElementCollector& Collector) const override
		{
			QUICK_SCOPE_CYCLE_COUNTER(STAT_TintedSpriteSceneProxy_GetDynamicMeshElements);

			const FTexture* TextureResource = Texture ? Texture->GetResource() : nullptr;
			if (!TextureResource)
			{
				return;
			}

			const float UL = ComponentUL > 0.0f ? ComponentUL : TextureResource->GetSizeX();
			const float VL = ComponentVL > 0.0f ? ComponentVL : TextureResource->GetSizeY();

			for (int32 ViewIndex = 0; ViewIndex < Views.Num(); ++ViewIndex)
			{
				if (!(VisibilityMap & (1u << ViewIndex)))
				{
					continue;
				}

				const FSceneView* View = Views[ViewIndex];
				const FVector2D SpriteSize = GetSpriteSize(*View, UL, VL);

				FPrimitiveDrawInterface* PDI = Collector.GetPDI(ViewIndex);
				PDI->DrawSprite(Origin, SpriteSize.X, SpriteSize.Y, TextureResource, GetSpriteColor(*View),
				              GetDepthPriorityGroup(View), U, UL, V, VL, SE_BLEND_Masked, OpacityMaskRefVal);

#if !(UE_BUILD_SHIPPING || UE_BUILD_TEST)
				RenderBounds(PDI, View->Family->EngineShowFlags, GetBounds(), IsSelected());
#endif
			}
		}

		virtual uint32 GetMemoryFootprint() const override
		{
			return sizeof(*this) + GetAllocatedSize();
		}

		virtual SIZE_T GetTypeHash() const override
		{
			static size_t UniquePointer;
			return reinterpret_cast<size_t>(&UniquePointer);
		}
		//~ End FPrimitiveSceneProxy Interface

	private:

		FVector2D GetSpriteSize(const FSceneView& View, float UL, float VL) const
		{
			float ViewScale = Scale;

			const FMatrix& ViewToClip = View.ViewMatrices.GetViewToClip();
			const bool bIsPerspective = ViewToClip.M[3][3] != 1.0f;

			if (bIsScreenSizeScaled && bIsPerspective)
			{
				const float ZoomFactor = FMath::Min(ViewToClip.M[0][0], ViewToClip.M[1][1]);
				if (ZoomFactor != 0.0f)
				{
					const float Radius = View.WorldToScreen(Origin).W * (ScreenSize / ZoomFactor);
					if (Radius < 1.0f)
					{
						ViewScale *= Radius;
					}
				}
			}

#if WITH_EDITORONLY_DATA
			ViewScale *= EditorScale;
#endif
			return FVector2D(ViewScale * UL, ViewScale * VL);
		}

		FLinearColor GetSelectionTint(const FSceneView& View) const
		{
#if WITH_EDITOR
			if (View.bHasSelectedComponents && !IsIndividuallySelected())
			{
				return GEngine->GetSubduedSelectionOutlineColor();
			}
#endif
			if (IsSelected())
			{
				return GEngine->GetSelectedMaterialColor();
			}
			if (IsHovered())
			{
				return GEngine->GetHoveredMaterialColor();
			}
			return FLinearColor::Black;
		}

		FLinearColor GetSpriteColor(const FSceneView& View) const
		{
			FLinearColor SpriteColor;

			if (View.Family->EngineShowFlags.ActorColoration && !IsSelected())
			{
				SpriteColor = GetPrimitiveColor();
			}
			else if (bIsActorLocked)
			{
				SpriteColor = FLinearColor::Red;
			}
			else
			{
				constexpr float HighlightScale = 5.0f;
				SpriteColor = FLinearColor::White
					+ GetSelectionTint(View) * GEngine->SelectionHighlightIntensityBillboards * HighlightScale;
			}

			SpriteColor.A = 1.0f;
			return SpriteColor * Color;
		}

		FVector Origin;
		const float ScreenSize;
		const UTexture2D* Texture;
		const float Scale;
		const float U;
		const float V;
		const float ComponentUL;
		const float ComponentVL;
		const float OpacityMaskRefVal;
		const FLinearColor Color;
		const bool bIsScreenSizeScaled;
		bool bIsActorLocked = false;
#if WITH_EDITORONLY_DATA
		int32 SpriteCategoryIdx = INDEX_NONE;
		const float EditorScale;
#endif
	};
}

UTintedBillboardComponent::UTintedBillboardComponent() : SpriteColor(FLinearColor::White)
{
	PrimaryComponentTick.bCanEverTick = false;
	PrimaryComponentTick.bStartWithTickEnabled = false;
	bAllowAnyoneToDestroyMe = true;
}

void UTintedBillboardComponent::SetSpriteColor(const FLinearColor InNewColor)
{
	if (!SpriteColor.Equals(InNewColor))
	{
		SpriteColor = InNewColor;
		MarkRenderStateDirty();
	}
}

FPrimitiveSceneProxy* UTintedBillboardComponent::CreateSceneProxy()
{
	float SpriteScale = 1.0f;
#if WITH_EDITOR
	if (GetOwner())
	{
		SpriteScale = GetOwner()->SpriteScale;
	}
#endif
	return new FTintedSpriteSceneProxy(this, SpriteScale, SpriteColor);
}
