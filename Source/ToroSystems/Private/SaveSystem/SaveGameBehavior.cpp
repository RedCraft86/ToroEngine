// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "SaveSystem/SaveGameBehavior.h"
#include "Behaviors/Misc/IdentityBehavior.h"
#include "SaveSystem/SaveGameSubsystem.h"
#include "Utilities/ToroLogging.h"
#include "GameFramework/Actor.h"
#include "Containers/Ticker.h"

USaveGameBehavior::USaveGameBehavior()
	: bListenSaveRequest(false)
	, IdentityRef(this, true)
{
	BehaviorId = FGuid::NewDeterministicGuid(TEXT("SaveGame"));
}

bool USaveGameBehavior::CaptureActor()
{
	if (!IsActive() || !SaveSystem.IsValid())
	{
		return false;
	}

	FSlottedSaveContainer& Container = SaveSystem->GetSlotted();
	const FToroIdentity Identity = IdentityRef->GetIdentity();
	if (!Identity.IsValid())
	{
		return false;
	}

	if (FActorSaveRecord* Record = Container.GetActorRecord(Identity, true))
	{
		return Record->Push(*GetOwner()) != ESaveGameRecordResult::Failed;
	}

	FActorSaveRecord NewRecord;
	if (NewRecord.Push(*GetOwner()) == ESaveGameRecordResult::Failed)
	{
		return false;
	}

	*Container.GetActorRecord(Identity) = MoveTemp(NewRecord);
	return true;
}

bool USaveGameBehavior::RestoreActor()
{
	if (!IsActive() || !SaveSystem.IsValid())
	{
		return false;
	}

	FSlottedSaveContainer& Container = SaveSystem->GetSlotted();
	if (const FActorSaveRecord* Record = Container.GetActorRecord(IdentityRef->GetIdentity(), true))
	{
		return Record->Pull(*GetOwner()) != ESaveGameRecordResult::Failed;
	}

	return false;
}

void USaveGameBehavior::OnSaveRequested()
{
	CaptureActor();
}

void USaveGameBehavior::BeginPlay()
{
	Super::BeginPlay();
	if (!IdentityRef->GetIdentity().IsValid())
	{
		TORO_LOG(Error,
			TEXT("Behavior %s[%s] requires a valid identity provided by UIdentityBehavior, but it is invalid."),
			*GetNameSafe(GetOwner()), *GetNameSafe(this)
		);

		Deactivate();
		return;
	}

	SaveSystem = USaveGameSubsystem::Get(this);
	if (SaveSystem.IsValid() && bListenSaveRequest)
	{
		SaveSystem->OnSlotSaveRequest().AddUObject(this, &USaveGameBehavior::OnSaveRequested);
	}

	ExecuteOnGameThread(*FString(TEXT("Load_") + GetOwner()->GetName()), [WeakThis = TWeakObjectPtr(this)]()
	{
		if (WeakThis.IsValid())
		{
			WeakThis->RestoreActor();
		}
	});
}

void USaveGameBehavior::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	SaveSystem.Reset();
	Super::EndPlay(EndPlayReason);
}
