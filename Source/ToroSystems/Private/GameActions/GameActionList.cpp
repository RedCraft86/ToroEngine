// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameActions/GameActionList.h"
#include "GameActions/GameActionBase.h"

int32 FGameActionList::NumActions() const
{
	int32 Count = 0;
	ForEach([&Count](UGameActionBase&) -> bool
	{
		Count++;
		return true;
	});
	return Count;
}

void FGameActionList::Tick(float DeltaTime) const
{
	ForEach([DeltaTime](UGameActionBase& Action) -> bool
	{
		Action.Tick(DeltaTime);
		return true;
	});
}

void FGameActionList::Trigger(UObject* Instigator) const
{
	ForEach([Instigator](UGameActionBase& Action) -> bool
	{
		Action.Trigger(Instigator);
		return true;
	});
}

void FGameActionList::Initialize(UWorld& World) const
{
	ForEach([&World](UGameActionBase& Action) -> bool
	{
		Action.Initialize(World);
		return true;
	});
}

void FGameActionList::ForEach(TFunctionRef<bool(UGameActionBase&)> Func) const
{
	for (UGameActionBase* Action : Actions)
	{
		if (!IsValid(Action))
		{
			continue;
		}

		if (!Func(*Action))
		{
			break;
		}
	}
}

void FGameActionList::AddAction(UObject* Outer, const TSubclassOf<UGameActionBase>& Class, EObjectFlags Flags)
{
	if (IsValid(Outer) && IsValid(Class)
		&& !Class->HasAnyClassFlags(CLASS_Abstract | CLASS_Deprecated | CLASS_NewerVersionExists))
	{
		Actions.Add(NewObject<UGameActionBase>(Outer, Class, NAME_None,
			Outer->GetMaskedFlags(RF_PropagateToSubObjects) | Flags
		));
	}
}
