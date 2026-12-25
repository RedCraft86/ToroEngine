// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameActions/GameActionBase.h"
#include "Engine/World.h"

void UGameActionBase::Tick(float DeltaTime)
{
	ReceiveTick(DeltaTime);
}

void UGameActionBase::Trigger(UObject* Instigator)
{
	ReceiveTrigger(Instigator);
}

void UGameActionBase::Initialize(UWorld& InWorld)
{
	World = &InWorld;
	ReceiveInitialize();
}

UWorld* UGameActionBase::GetWorld() const
{
	return World.Get();
}
