// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Actors/ToroCharacter.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/PlayerController.h"
#if WITH_EDITOR
#include "UObject/Script.h"
#include "Engine/World.h"
#endif

AToroCharacter::AToroCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;

#if WITH_EDITORONLY_DATA
	bRunConstructionScriptOnDrag = true;
#endif
	SetCanBeDamaged(false);
}

bool AToroCharacter::GetLookTargetLocation_Implementation(FVector& Location) const
{
	Location = FVector::ZeroVector;
	return false;
}

FVector AToroCharacter::GetLookAnchorLocation_Implementation() const
{
	return GetActorTransform().TransformPosition(FVector(0.0, 0.0, BaseEyeHeight));
}

bool AToroCharacter::TeleportTo(const FVector& DestLocation, const FRotator& DestRotation, bool bIsATest, bool bNoCheck)
{
	if (Super::TeleportTo(DestLocation, DestRotation, bIsATest, bNoCheck))
	{
		APlayerController* PC = GetController<APlayerController>();
		if (!bIsATest && IsValid(PC))
		{
			PC->SetControlRotation(DestRotation);
		}
		return true;
	}
	return false;
}

void AToroCharacter::Tick(float DeltaSeconds)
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

void AToroCharacter::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	BaseEyeHeight = GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight_WithoutHemisphere();
}
