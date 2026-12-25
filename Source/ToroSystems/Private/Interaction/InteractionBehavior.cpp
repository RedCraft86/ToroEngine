// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Interaction/InteractionBehavior.h"
#include "Interaction/InteractTriggerBehavior.h"

UInteractionBehavior::UInteractionBehavior()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = true;
	PrimaryComponentTick.TickInterval = 0.1f;
	bAutoActivate = true;

	BehaviorId = FGuid::NewDeterministicGuid(TEXT("Interactor"));
}

bool UInteractionBehavior::IsInteracting() const
{
	const AActor* Owner = GetOwner();
	return FocusTarget.IsValid() && IsValid(Owner)
		&& FocusTarget->GetInstigator() == Owner;
}

const UInteractTriggerBehavior* UInteractionBehavior::GetFocusTarget() const
{
	return FocusTarget.Get();
}

bool UInteractionBehavior::StartInteraction() const
{
	if (IsInteracting() || !OnGetFocusTargetEvent.IsBound() || !IsActive())
	{
		return false;
	}

	return FocusTarget.IsValid()
		&& FocusTarget->StartTrigger(GetOwner())
		&& IsInteracting();
}

void UInteractionBehavior::StopInteraction() const
{
	if (IsInteracting())
	{
		FocusTarget->StopTrigger();
	}
}

void UInteractionBehavior::SetFocusTarget(UInteractTriggerBehavior* NewTarget)
{
	if (!IsValid(NewTarget))
	{
		NewTarget = nullptr;
	}

	if (FocusTarget.Get() == NewTarget && !FocusTarget.IsStale())
	{
		return;
	}

	StopInteraction();
	FocusTarget = NewTarget;
	OnFocusTargetChangedEvent.Broadcast(FocusTarget.Get());
}

void UInteractionBehavior::Deactivate()
{
	Super::Deactivate();
	SetFocusTarget(nullptr);
}

void UInteractionBehavior::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	SetFocusTarget(nullptr);
	Super::EndPlay(EndPlayReason);
}

void UInteractionBehavior::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* TickFunc)
{
	Super::TickComponent(DeltaTime, TickType, TickFunc);
	if (OnGetFocusTargetEvent.IsBound() && IsActive())
	{
		SetFocusTarget(OnGetFocusTargetEvent.Execute());
	}
}
