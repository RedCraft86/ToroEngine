// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameActions/Behaviors/GameActionBehavior.h"

UGameActionBehavior::UGameActionBehavior()
{
	PrimaryComponentTick.bCanEverTick = true;
}

bool UGameActionBehavior::OnExecute(UObject* Instigator)
{
	if (IsValid(Instigator) && Actions.NumActions() > 0)
	{
		Actions.Trigger(Instigator);
		return true;
	}

	return false;
}

void UGameActionBehavior::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* TickFunc)
{
	Super::TickComponent(DeltaTime, TickType, TickFunc);
	Actions.Tick(DeltaTime);
}

void UGameActionBehavior::BeginPlay()
{
	Super::BeginPlay();
	Actions.Initialize(*GetWorld());
}
