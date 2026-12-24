// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Behaviors/Triggers/TriggerBehaviorBase.h"
#include "GameFramework/Actor.h"

UTriggerBehaviorBase::UTriggerBehaviorBase()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = true;
	PrimaryComponentTick.TickGroup = TG_DuringPhysics;
	bAutoActivate = true;
}

bool UTriggerBehaviorBase::IsTriggerable() const
{
	return LockAfter != 0 && IsActive();
}

bool UTriggerBehaviorBase::IsTriggered() const
{
	return Instigator.IsValid();
}

AActor* UTriggerBehaviorBase::GetInstigator() const
{
	return Instigator.Get();
}

float UTriggerBehaviorBase::GetHoldPercentage() const
{
	if (!IsTriggered())
	{
		return 0.0f;
	}

	if (HoldTime <= 0.0f || ElapsedTime >= HoldTime)
	{
		return 1.0f;
	}

	return FMath::Clamp(ElapsedTime / HoldTime, 0.0f, 1.0f);
}

void UTriggerBehaviorBase::Unlock(int32 NewLimit)
{
	LockAfter = FMath::Max(NewLimit, -1);
}

bool UTriggerBehaviorBase::StartTrigger(AActor* InInstigator)
{
	if (IsTriggered() || !IsTriggerable() || !IsValid(InInstigator))
	{
		return false;
	}

	ElapsedTime = 0.0;
	bStartTriggered = false;
	Instigator = InInstigator;
	if (HoldTime <= 0.0f)
	{
		BroadcastStart();
	}

	return true;
}

void UTriggerBehaviorBase::StopTrigger()
{
	AActor* Object = Instigator.Get();
	Instigator.Reset();

	if (bStartTriggered)
	{
		bStartTriggered = false;
		OnTriggerEndedDelegate.Broadcast(Object);
		OnTriggerEndedEvent.Broadcast(Object);
	}

	ElapsedTime = 0.0;
}

void UTriggerBehaviorBase::BroadcastStart()
{
	AActor* Object = Instigator.Get();
	bStartTriggered = true;
	if (LockAfter > 0)
	{
		LockAfter--;
	}

	OnTriggerStartedDelegate.Broadcast(Object);
	OnTriggerStartedEvent.Broadcast(Object);
}

void UTriggerBehaviorBase::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* TickFunc)
{
	Super::TickComponent(DeltaTime, TickType, TickFunc);
	if (AActor* Object = Instigator.Get())
	{
		ElapsedTime += DeltaTime;
		const double AdjustedTime = ElapsedTime - HoldTime;
		if (AdjustedTime >= 0.0)
		{
			if (!bStartTriggered)
			{
				BroadcastStart();
			}

			if (!bStartTriggered || Instigator.Get() != Object)
			{
				return;
			}

			WhileTriggeredDelegate.Broadcast(Object, AdjustedTime, DeltaTime);
			WhileTriggeredEvent.Broadcast(Object, AdjustedTime, DeltaTime);
		}
	}
	else if (Instigator.IsStale())
	{
		StopTrigger();
	}
}

void UTriggerBehaviorBase::Deactivate()
{
	Super::Deactivate();
	StopTrigger();
}
