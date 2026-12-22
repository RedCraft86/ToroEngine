// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "DataTypes/ToroWidgetOverrides.h"
#include "Blueprint/UserWidget.h"
#include "UObject/UObjectHash.h"

FToroWidgetOverrides::FToroWidgetOverrides(const TSubclassOf<UUserWidget>& ParentClass)
	: Parent(ParentClass)
{
}

TArray<UClass*> FToroWidgetOverrides::GetNativeClasses(EClassFlags ExcludeFlags) const
{
	const TSubclassOf<UUserWidget> ParentClass = Parent.LoadSynchronous();
	if (!ParentClass)
	{
		return {};
	}

	TArray<UClass*> NativeClasses;
	GetDerivedClasses(ParentClass, NativeClasses, true);
	NativeClasses.RemoveAll([ExcludeFlags](const UClass* Class)
	{
		return !Class->HasAnyClassFlags(CLASS_Native) || Class->HasAnyClassFlags(ExcludeFlags);
	});

	TSet<const UClass*> NativeParents;
	for (const UClass* Class : NativeClasses)
	{
		NativeParents.Add(Class->GetSuperClass());
	}

	NativeClasses.RemoveAll([&NativeParents](const UClass* Class)
	{
		return NativeParents.Contains(Class);
	});

    return NativeClasses;
}

void FToroWidgetOverrides::Add(const TSubclassOf<UUserWidget>& NativeClass, const FSoftClassPath& OverridePath)
{
	if (NativeClass)
	{
		Overrides.Add(NativeClass.Get()) = OverridePath;
	}
}

TSubclassOf<UUserWidget> FToroWidgetOverrides::Get(const TSubclassOf<UUserWidget>& NativeClass) const
{
	const TSubclassOf<UUserWidget> ParentClass = Parent.LoadSynchronous();
	if (!ParentClass || !NativeClass
		|| NativeClass == ParentClass
		|| !NativeClass->IsChildOf(ParentClass))
	{
		return nullptr;
	}

	if (const TSoftClassPtr<UUserWidget>* Override = Overrides.Find(NativeClass.Get()))
	{
		TSubclassOf<UUserWidget> OverrideClass = Override->LoadSynchronous();
		if (OverrideClass && OverrideClass->IsChildOf(NativeClass))
		{
			return OverrideClass;
		}

		return NativeClass->HasAnyClassFlags(CLASS_Abstract) ? nullptr : NativeClass;
	}

	return nullptr;
}
