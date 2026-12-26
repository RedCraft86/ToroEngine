// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Behaviors/Triggers/TriggerBehaviorBase.h"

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
	return InstigatorObj.IsValid();
}

UObject* UTriggerBehaviorBase::GetInstigator() const
{
	return InstigatorObj.Get();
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

bool UTriggerBehaviorBase::StartTrigger(UObject* Instigator)
{
	if (IsTriggered() || !IsTriggerable() || !IsValid(Instigator))
	{
		return false;
	}

	ElapsedTime = 0.0;
	bStartTriggered = false;
	InstigatorObj = Instigator;
	if (HoldTime <= 0.0f)
	{
		BroadcastStart();
	}

	return true;
}

void UTriggerBehaviorBase::StopTrigger()
{
	UObject* Object = InstigatorObj.Get();
	InstigatorObj.Reset();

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
	UObject* Object = InstigatorObj.Get();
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
	if (UObject* Object = InstigatorObj.Get())
	{
		ElapsedTime += DeltaTime;
		const double AdjustedTime = ElapsedTime - HoldTime;
		if (AdjustedTime >= 0.0)
		{
			if (!bStartTriggered)
			{
				BroadcastStart();
			}

			if (!bStartTriggered || InstigatorObj.Get() != Object)
			{
				return;
			}

			WhileTriggeredDelegate.Broadcast(Object, AdjustedTime, DeltaTime);
			WhileTriggeredEvent.Broadcast(Object, AdjustedTime, DeltaTime);
		}
	}
	else if (InstigatorObj.IsStale())
	{
		StopTrigger();
	}
}

void UTriggerBehaviorBase::Deactivate()
{
	Super::Deactivate();
	StopTrigger();
}
