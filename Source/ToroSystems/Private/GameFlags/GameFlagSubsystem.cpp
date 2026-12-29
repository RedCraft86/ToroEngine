// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameFlags/GameFlagSubsystem.h"
#include "SaveSystem/SaveGameSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "Utilities/ToroLogging.h"
#include "Engine/GameInstance.h"
#include "Algo/AllOf.h"
#include "Algo/AnyOf.h"

static_assert(UGameFlagSubsystem::AllFlagScopes == 7);

UGameFlagSubsystem* UGameFlagSubsystem::Get(const UObject* Context)
{
	const UGameInstance* GI = UGameplayStatics::GetGameInstance(Context);
	return IsValid(GI) ? GI->GetSubsystem<UGameFlagSubsystem>() : nullptr;
}

bool UGameFlagSubsystem::AddGameFlag(const UObject* Context, FGameplayTag Flag, EGameFlagScope Scope)
{
	UGameFlagSubsystem* Subsystem = UGameFlagSubsystem::Get(Context);
	if (!IsValid(Subsystem) || !Flag.IsValid() || Scope == EGameFlagScope::None)
	{
		return false;
	}

	return Subsystem->AddFlag(Flag, Scope, Context);
}

bool UGameFlagSubsystem::ClearGameFlag(const UObject* Context, FGameplayTag Flag, EGameFlagScope Scope)
{
	UGameFlagSubsystem* Subsystem = UGameFlagSubsystem::Get(Context);
	if (!IsValid(Subsystem) || !Flag.IsValid() || Scope == EGameFlagScope::None)
	{
		return false;
	}

	return Subsystem->ClearFlag(Flag, Scope, Context);
}

bool UGameFlagSubsystem::HasGameFlag(const UObject* Context, FGameplayTag Flag, int32 Scope)
{
	const UGameFlagSubsystem* Subsystem = UGameFlagSubsystem::Get(Context);
	if (!IsValid(Subsystem) || !Flag.IsValid() || Scope == 0)
	{
		return false;
	}

	return Subsystem->HasFlag(Flag, Scope);
}

bool UGameFlagSubsystem::CheckGameFlags(const UObject* Context,
	const TSet<FGameplayTag>& FlagsToCheck, EGameFlagCheckType CheckType, int32 Scope)
{
	const UGameFlagSubsystem* Subsystem = UGameFlagSubsystem::Get(Context);
	if (!IsValid(Subsystem))
	{
		return false;
	}

	return Subsystem->CheckFlags(FlagsToCheck, CheckType, Scope);
}

bool UGameFlagSubsystem::AddFlag(FGameplayTag Flag, EGameFlagScope Scope, const UObject* Owner)
{
	if (!Flag.IsValid() || Scope == EGameFlagScope::None)
	{
		return false;
	}

	if (Scope == EGameFlagScope::Session && !IsValid(Owner))
	{
		TORO_LOG(Error, TEXT("AddFlag with 'Session' as scope requires a valid Owner"));
		return false;
	}

	if (Scope == EGameFlagScope::Session)
	{
		if (const TSharedRef<FRequestSet>* Requests = SessionFlags.Find(Flag))
		{
			const bool bHadFlag = HasFlag(Flag, static_cast<int32>(EGameFlagScope::Session));
			const bool bAddedFlag = Requests->Get().Add(Owner, true);

			return bHadFlag ? bAddedFlag : ProcessFlagChanged(bAddedFlag, Flag, Scope, true);
		}

		const TSharedRef<FRequestSet>& Requests = SessionFlags.Add(Flag, FRequestSet::Make());
		Requests->OnChanged().AddUObject(this, &UGameFlagSubsystem::OnSessionRequestsChanged, Flag);
		return ProcessFlagChanged(Requests->Add(Owner, true), Flag, Scope, true);
	}

	if (SaveSystem.IsValid())
	{
		if (Scope == EGameFlagScope::GlobalSave)
		{
			return ProcessFlagChanged(SaveSystem->GetGlobal().AddFlag(Flag), Flag, Scope, true);
		}

		return ProcessFlagChanged(SaveSystem->GetSlotted().AddFlag(Flag), Flag, Scope, true);
	}

	TORO_LOG(Error, TEXT("AddFlag called with a saving scope but SaveSystem is null"));
	return false;
}

bool UGameFlagSubsystem::ClearFlag(FGameplayTag Flag, EGameFlagScope Scope, const UObject* Owner)
{
	if (!Flag.IsValid() || Scope == EGameFlagScope::None)
	{
		return false;
	}

	if (Scope == EGameFlagScope::Session && !IsValid(Owner))
	{
		TORO_LOG(Error, TEXT("ClearFlag with 'Session' as scope requires a valid Owner"));
		return false;
	}

	if (Scope == EGameFlagScope::Session)
	{
		if (const TSharedRef<FRequestSet>* Requests = SessionFlags.Find(Flag))
		{
			const bool bRemoved = Requests->Get().Remove(Owner, true);
			if (bRemoved && !HasFlag(Flag, static_cast<int32>(EGameFlagScope::Session)))
			{
				SessionFlags.Remove(Flag);
				return ProcessFlagChanged(true, Flag, Scope, false);
			}

			return bRemoved;
		}

		return false;
	}

	if (SaveSystem.IsValid())
	{
		if (Scope == EGameFlagScope::GlobalSave)
		{
			return ProcessFlagChanged(SaveSystem->GetGlobal().RemoveFlag(Flag), Flag, Scope, false);
		}

		return ProcessFlagChanged(SaveSystem->GetSlotted().RemoveFlag(Flag), Flag, Scope, false);
	}

	TORO_LOG(Error, TEXT("ClearFlag called with a saving scope but SaveSystem is null"));
	return false;
}

bool UGameFlagSubsystem::HasFlag(FGameplayTag Flag, int32 Scope) const
{
	if (!Flag.IsValid() || Scope == 0)
	{
		return false;
	}

	const auto IncludesScope = [Scope](EGameFlagScope FlagScope)
	{
		return (Scope & static_cast<int32>(FlagScope)) != 0;
	};

	if (IncludesScope(EGameFlagScope::Session))
	{
		if (const TSharedRef<FRequestSet>* Requests = SessionFlags.Find(Flag))
		{
			for (const TWeakObjectPtr<const UObject>& Owner : *Requests->Get())
			{
				if (Owner.IsValid())
				{
					return true;
				}
			}
		}
	}

	if (Scope == static_cast<int32>(EGameFlagScope::Session))
	{
		return false;
	}

	if (!SaveSystem.IsValid())
	{
		TORO_LOG(Error, TEXT("HasFlag called with a saving scope but SaveSystem is null"));
		return false;
	}

	return (IncludesScope(EGameFlagScope::GlobalSave) && SaveSystem->GetGlobal().HasFlag(Flag))
		|| (IncludesScope(EGameFlagScope::SlotSave) && SaveSystem->GetSlotted().HasFlag(Flag));
}

bool UGameFlagSubsystem::CheckFlags(const TSet<FGameplayTag>& FlagsToCheck,
	EGameFlagCheckType CheckType, int32 Scope) const
{
	if (Scope == 0)
	{
		return false;
	}

	const auto Has = [this, Scope](const FGameplayTag& Flag)
	{
		return HasFlag(Flag, Scope);
	};

	switch (CheckType)
	{
	case EGameFlagCheckType::IncludeAny:
		return Algo::AnyOf(FlagsToCheck, Has);

	case EGameFlagCheckType::IncludeAll:
		return Algo::AllOf(FlagsToCheck, Has);

	case EGameFlagCheckType::ExcludeAny:
		return !Algo::AnyOf(FlagsToCheck, Has);

	case EGameFlagCheckType::ExcludeAll:
		return !Algo::AllOf(FlagsToCheck, Has);
	}

	checkNoEntry();
	return false;
}

bool UGameFlagSubsystem::ProcessFlagChanged(bool bChanged, FGameplayTag Flag, EGameFlagScope Scope, bool bAdded) const
{
	if (bChanged)
	{
		if (Scope == EGameFlagScope::GlobalSave)
		{
			const ESaveGameIOResult Result = SaveSystem->SaveGlobal();
			if (Result != ESaveGameIOResult::Success)
			{
				TORO_LOG(Error, TEXT("Failed to save global flag change for '%s' (result %s)."),
					*Flag.ToString(), *ToroEngine::Logging::EnumToString<ESaveGameIOResult>(Result));
			}
		}

		OnFlagChangedEvent.Broadcast(Flag, Scope, bAdded);
		OnFlagChangedBP.Broadcast(Flag, Scope, bAdded);
	}
	return bChanged;
}

void UGameFlagSubsystem::OnSessionRequestsChanged(FGameplayTag Flag)
{
	if (!HasFlag(Flag, static_cast<int32>(EGameFlagScope::Session)))
	{
		SessionFlags.Remove(Flag);
		ProcessFlagChanged(true, Flag, EGameFlagScope::Session, false);
	}
}

void UGameFlagSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	SaveSystem = USaveGameSubsystem::Get(this);
}
