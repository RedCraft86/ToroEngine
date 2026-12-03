// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Behaviors/ActorBehaviorBase.h"
#if WITH_EDITOR
#include "GameFramework/Actor.h"
#include "Misc/DataValidation.h"
#include "Misc/UObjectToken.h"
#endif

#define LOCTEXT_NAMESPACE "ToroSystems"
UActorBehaviorBase::UActorBehaviorBase()
{
	PrimaryComponentTick.bCanEverTick = false;
	bAllowAnyoneToDestroyMe = false;
	bAutoActivate = true;
}

void UActorBehaviorBase::OnConstruction()
{
	if (!IsTemplate() && !BehaviorId.IsValid())
	{
		BehaviorId = FGuid::NewGuid();
	}
	Super::OnConstruction();
}

#if WITH_EDITOR
void UActorBehaviorBase::PostDuplicate(EDuplicateMode::Type DuplicateMode)
{
	Super::PostDuplicate(DuplicateMode);
	if (DuplicateMode == EDuplicateMode::Normal && !IsTemplate())
	{
		BehaviorId = FGuid::NewGuid();
	}
}

void UActorBehaviorBase::PostEditImport()
{
	Super::PostEditImport();
	if (!IsTemplate())
	{
		BehaviorId = FGuid::NewGuid();
	}
}

EDataValidationResult UActorBehaviorBase::IsDataValid(FDataValidationContext& Context) const
{
	const EDataValidationResult SuperResult = Super::IsDataValid(Context);

	const AActor* OwnerActor = GetOwner();
	const TSubclassOf<UActorBehaviorBase> CheckClass = DuplicateCheckClass();
	if (!IsValid(CheckClass) || !IsValid(OwnerActor))
	{
		return SuperResult;
	}

	TArray<UToroActorComponent*> Components;
	OwnerActor->GetComponents(CheckClass, Components);
	if (Components.ContainsByPredicate([this](const UToroActorComponent* Component) -> bool
	{
		return IsValid(Component) && Component != this;
	}))
	{
		Context.AddMessage(EMessageSeverity::Error)
			->AddToken(FTextToken::Create(FText::Format(LOCTEXT("ActorBehaviorOverLimitP1",
				"Behavior {0} on actor "), FText::FromString(GetName())
			)))
			->AddToken(FUObjectToken::Create(OwnerActor))
			->AddToken(FTextToken::Create(FText::Format(LOCTEXT("ActorBehaviorOverLimitP2",
				" exceeds the limit. Only one behavior of class '{0}' (including subclasses) is allowed per actor."),
				FText::FromString(GetNameSafe(CheckClass))
			)));

		return EDataValidationResult::Invalid;
	}

	return SuperResult;
}
#endif
#undef LOCTEXT_NAMESPACE
