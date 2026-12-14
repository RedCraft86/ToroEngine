// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Behaviors/ActorBehaviorBase.h"
#include "Behaviors/ActorBehaviorRef.h"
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
	EDataValidationResult Result = Super::IsDataValid(Context);
	if (CheckDuplicates(Context) == EDataValidationResult::Invalid)
	{
		Result = EDataValidationResult::Invalid;
	}
	if (CheckDependencies(Context) == EDataValidationResult::Invalid)
	{
		Result = EDataValidationResult::Invalid;
	}
	return Result;
}

EDataValidationResult UActorBehaviorBase::CheckDuplicates(FDataValidationContext& Context) const
{
	const AActor* OwnerActor = GetOwner();
	const TSubclassOf<UActorBehaviorBase> CheckClass = DuplicateCheckClass();
	if (!IsValid(CheckClass) || !IsValid(OwnerActor))
	{
		return EDataValidationResult::Valid;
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
				" exceeds the limit. Only one behavior of class '{0}' is allowed per actor."),
				FText::FromString(GetNameSafe(CheckClass))
			)));

		return EDataValidationResult::Invalid;
	}

	return EDataValidationResult::Valid;
}

EDataValidationResult UActorBehaviorBase::CheckDependencies(FDataValidationContext& Context) const
{
	TArray<TPair<FName, const FActorBehaviorRef*>> References;
	GetDependencies(References);

	bool bHasIssues = false;
	const AActor* OwnerActor = GetOwner();
	for (const TPair<FName, const FActorBehaviorRef*>& Reference : References)
	{
		if (!IsValid(Reference.Value->Fetch()))
		{
			bHasIssues = true;
			if (Reference.Value->IsRequired())
			{
				Context.AddMessage(EMessageSeverity::Error)
					->AddToken(FTextToken::Create(FText::Format(LOCTEXT("ActorBehaviorDependencyRequiredP1",
						"Behavior {0} on actor "), FText::FromString(GetName())
					)))
					->AddToken(FUObjectToken::Create(OwnerActor))
					->AddToken(FTextToken::Create(FText::Format(LOCTEXT("ActorBehaviorDependencyRequiredP2",
						" requires another behavior of class '{0}' to function. This will assert if unfulfilled."),
						FText::FromString(GetNameSafe(Reference.Value->GetClass()))
					)));
			}
			else
			{
				Context.AddMessage(EMessageSeverity::Warning)
					->AddToken(FTextToken::Create(FText::Format(LOCTEXT("ActorBehaviorDependencyOptionalP1",
						"Behavior {0} on actor "), FText::FromString(GetName())
					)))
					->AddToken(FUObjectToken::Create(OwnerActor))
					->AddToken(FTextToken::Create(FText::Format(LOCTEXT("ActorBehaviorDependencyOptionalP2",
						" optionally needs another behavior of class '{0}' to function."
						" Behavior functionality may be reduced if left unfulfilled."),
						FText::FromString(GetNameSafe(Reference.Value->GetClass()))
					)));
			}
		}
	}

	return bHasIssues ? EDataValidationResult::Invalid : EDataValidationResult::Valid;
}
#endif
#undef LOCTEXT_NAMESPACE
