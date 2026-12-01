// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Actors/ToroVolume.h"
#if WITH_EDITOR
#include "UObject/Script.h"
#include "Engine/World.h"
#endif

AToroVolume::AToroVolume()
{
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;

#if WITH_EDITORONLY_DATA
	bRunConstructionScriptOnDrag = true;
#endif
	SetCanBeDamaged(false);
}

void AToroVolume::Tick(float DeltaSeconds)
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

#if WITH_EDITOR
void AToroVolume::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	VolumeColor.A = 255;
	BrushColor = VolumeColor;
	bColored = bColoredVolume;
}
#endif
