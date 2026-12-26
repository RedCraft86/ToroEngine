// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Behaviors/Triggers/OverlapTriggerBehavior.h"
#include "GamePlayer/ToroPlayerCharacter.h"
#include "GameFramework/Actor.h"

UOverlapTriggerBehavior::UOverlapTriggerBehavior()
	: AllowedActors({
		AToroPlayerCharacter::StaticClass()
	})
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = true;
	PrimaryComponentTick.TickGroup = TG_DuringPhysics;
	bAutoActivate = true;
}

void UOverlapTriggerBehavior::CheckInitialOverlaps()
{
	if (IsTriggerable())
	{
		TSet<AActor*> InitialOverlaps;
		GetOwner()->GetOverlappingActors(InitialOverlaps);
		for (AActor* Actor : InitialOverlaps)
		{
			if (IsAllowedActor(Actor))
			{
				StartTrigger(Actor);
				break;
			}
		}
	}
}

bool UOverlapTriggerBehavior::IsAllowedActor(const AActor* Actor)
{
	if (!IsValid(Actor) || AllowedActors.IsEmpty())
	{
		return false;
	}

	for (const TSubclassOf<AActor>& Class : AllowedActors)
	{
		if (Class && Actor->IsA(Class))
		{
			return true;
		}
	}

	return false;
}

void UOverlapTriggerBehavior::OnBeginOverlap(AActor*, AActor* OtherActor)
{
	if (IsTriggerable() && IsAllowedActor(OtherActor))
	{
		StartTrigger(OtherActor);
	}
}

void UOverlapTriggerBehavior::OnEndOverlap(AActor*, AActor* OtherActor)
{
	if (IsTriggered() && InstigatorObj == OtherActor)
	{
		StopTrigger();
	}
}

void UOverlapTriggerBehavior::BeginPlay()
{
	Super::BeginPlay();
	if (AActor* OwnerActor = GetOwner())
	{
		OwnerActor->OnActorBeginOverlap.AddDynamic(this, &UOverlapTriggerBehavior::OnBeginOverlap);
		OwnerActor->OnActorEndOverlap.AddDynamic(this, &UOverlapTriggerBehavior::OnEndOverlap);

		InitialOverlapTimer = OwnerActor->GetWorldTimerManager().SetTimerForNextTick(
			this, &UOverlapTriggerBehavior::CheckInitialOverlaps);
	}
}

void UOverlapTriggerBehavior::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (AActor* OwnerActor = GetOwner())
	{
		OwnerActor->OnActorBeginOverlap.RemoveDynamic(this, &UOverlapTriggerBehavior::OnBeginOverlap);
		OwnerActor->OnActorEndOverlap.RemoveDynamic(this, &UOverlapTriggerBehavior::OnEndOverlap);
		OwnerActor->GetWorldTimerManager().ClearTimer(InitialOverlapTimer);
	}
	Super::EndPlay(EndPlayReason);
}
