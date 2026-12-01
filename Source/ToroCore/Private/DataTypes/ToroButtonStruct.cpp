// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "DataTypes/ToroButtonStruct.h"

void FToroButtonStruct::Trigger() const
{
	NativeDelegate.Broadcast();
	BPDelegate.Broadcast();
}

void FToroButtonStruct::ClearDelegates()
{
	NativeDelegate.Clear();
	BPDelegate.Clear();
}

void UToroButtonStructLibrary::BindOnTriggered(FToroButtonStruct& Target,
	const FToroButtonStructDelegateSingle& Delegate)
{
	if (Delegate.IsBound())
	{
		Target.BPDelegate.AddUnique(Delegate);
	}
}

void UToroButtonStructLibrary::UnbindOnTriggered(FToroButtonStruct& Target,
	const FToroButtonStructDelegateSingle& Delegate)
{
	if (Delegate.IsBound())
	{
		Target.BPDelegate.Remove(Delegate);
	}
}

void UToroButtonStructLibrary::ClearOnTriggered(FToroButtonStruct& Target)
{
	Target.ClearDelegates();
}

void UToroButtonStructLibrary::Trigger(FToroButtonStruct& Target)
{
	Target.Trigger();
}
