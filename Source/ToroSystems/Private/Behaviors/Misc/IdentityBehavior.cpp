// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Behaviors/Misc/IdentityBehavior.h"

UIdentityBehavior::UIdentityBehavior()
{
	BehaviorId = FGuid::NewDeterministicGuid(TEXT("Identity"));
}

const FToroIdentity& UIdentityBehavior::GetIdentity() const
{
	return Identity;
}

void UIdentityBehavior::SetIdentity(const FToroIdentity& InIdentity)
{
	Determinant.Empty();
	Identity = InIdentity;
}

void UIdentityBehavior::SetDeterminant(const FString& InDeterminant)
{
	if (Determinant != InDeterminant)
	{
		Determinant = InDeterminant;
		RebuildIdentity();
	}
}

void UIdentityBehavior::RebuildIdentity()
{
	Identity.RegenerateGuid(Determinant.TrimStartAndEnd().IsEmpty(), Determinant);
}

void UIdentityBehavior::OnConstruction()
{
	Super::OnConstruction();
	RebuildIdentity();
}

#if WITH_EDITOR
void UIdentityBehavior::RefreshCopiedIdentity()
{
	if (!IsTemplate())
	{
		Determinant.Reset();
		Identity.RegenerateGuid(false);
	}
}

void UIdentityBehavior::PostEditImport()
{
	Super::PostEditImport();
	RefreshCopiedIdentity();
}

void UIdentityBehavior::PostDuplicate(EDuplicateMode::Type DuplicateMode)
{
	Super::PostDuplicate(DuplicateMode);
	if (DuplicateMode == EDuplicateMode::Normal)
	{
		RefreshCopiedIdentity();
	}
}
#endif
