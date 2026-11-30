// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Components/ToroSceneComponent.h"
#if WITH_EDITOR
#include "Components/PrimitiveComponent.h"
#include "Components/BillboardComponent.h"
#include "UObject/Script.h"
#include "Misc/App.h"
#endif

UToroSceneComponent::UToroSceneComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	PrimaryComponentTick.bStartWithTickEnabled = false;

#if WITH_EDITORONLY_DATA
	bVisualizeComponent = true;
#endif
	bAllowAnyoneToDestroyMe = true;
}

void UToroSceneComponent::OnConstruction()
{
#if WITH_EDITOR
	FEditorScriptExecutionGuard ScriptGuard;
#endif
	ReceiveConstruction();
}

void UToroSceneComponent::OnRegister()
{
#if WITH_EDITORONLY_DATA
	bTickInEditor = TickInEditor;
#endif

	Super::OnRegister();
	OnConstruction();

#if WITH_EDITOR
	CheckForSpriteVisualization();
#endif
}

#if WITH_EDITOR
void UToroSceneComponent::OnChildAttached(USceneComponent* ChildComponent)
{
	Super::OnChildAttached(ChildComponent);
	CheckForSpriteVisualization();
}

void UToroSceneComponent::OnChildDetached(USceneComponent* ChildComponent)
{
	Super::OnChildDetached(ChildComponent);
	CheckForSpriteVisualization();
}

void UToroSceneComponent::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);
	if (IsValid(this) && !IsTemplate() && !HasAnyFlags(RF_BeginDestroyed | RF_FinishDestroyed))
	{
		OnConstruction();
		CheckForSpriteVisualization();
	}
}

void UToroSceneComponent::CheckForSpriteVisualization() const
{
	if (!SpriteComponent)
	{
		return;
	}

	if (!bVisualizeComponent || FApp::IsGame())
	{
		SpriteComponent->SetVisibility(false);
		return;
	}

	TArray<USceneComponent*> Children;
	GetChildrenComponents(true, Children);

	SpriteComponent->SetVisibility(true);
	for (USceneComponent* Child : Children)
	{
		if (!IsValid(Child) || Child == this)
		{
			continue;
		}

		const UPrimitiveComponent* Prim = Cast<UPrimitiveComponent>(Child);
		if (Child->bVisualizeComponent || (Prim && Prim->IsVisibleInEditor() && !Prim->IsVisualizationComponent()))
		{
			SpriteComponent->SetVisibility(false);
			break;
		}
	}
}
#endif
