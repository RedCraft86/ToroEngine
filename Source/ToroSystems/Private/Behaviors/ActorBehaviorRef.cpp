// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Behaviors/ActorBehaviorRef.h"
#include "GameFramework/Actor.h"

UActorBehaviorBase* FActorBehaviorRef::Fetch() const
{
	if (!IsValid(ClassType) || !Requester.IsValid())
	{
		return nullptr;
	}

	const AActor* Owner = Requester->GetOwner();
	if (!IsValid(Owner))
	{
		return nullptr;
	}

	TArray<UActorBehaviorBase*> Behaviors;
	Owner->GetComponents(ClassType, Behaviors);
	for (UActorBehaviorBase* Behavior : Behaviors)
	{
		if (IsValid(Behavior))
		{
			return Behavior;
		}
	}

	return nullptr;
}

UActorBehaviorBase* FActorBehaviorRef::Resolve()
{
	if (IsValid(ClassType)
		&& Requester.IsValid()
		&& Reference.IsValid()
		&& Reference->IsA(ClassType)
		&& Reference->GetOwner() == Requester->GetOwner())
	{
		return Reference.Get();
	}

	UActorBehaviorBase* Found = Fetch();
	Reference = Fetch();

	checkf(!bRequired || IsValid(Found),
		TEXT("Required behavior '%s' could not be resolved for '%s'."),
		*GetNameSafe(ClassType), *GetPathNameSafe(Requester.Get())
	);

	return Found;
}
