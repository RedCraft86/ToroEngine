// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Actors/ToroActor.h"
#include "Components/ToroSceneComponent.h"
#if WITH_EDITOR
#include "UObject/Script.h"
#include "Engine/World.h"
#endif

AToroActor::AToroActor()
{
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;

	SceneRoot = CreateDefaultSubobject<UToroSceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

#if WITH_EDITORONLY_DATA
	bRunConstructionScriptOnDrag = true;
#endif
	SetCanBeDamaged(false);
}

void AToroActor::Tick(float DeltaSeconds)
{
#if WITH_EDITOR
	if (bTickInEditor && GetWorld() && GetWorld()->WorldType == EWorldType::Editor)
	{
		FEditorScriptExecutionGuard ScriptGuard;
		Super::Tick(DeltaSeconds);
		return;
	}
#endif
	Super::Tick(DeltaSeconds);
}
