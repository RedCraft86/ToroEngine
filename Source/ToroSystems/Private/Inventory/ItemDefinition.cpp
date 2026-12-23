// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Inventory/ItemDefinition.h"
#if WITH_EDITOR
#include "Misc/DataValidation.h"
#endif

int32 UItemDefinition::GetPriority() const
{
	int32 Result = Priority;
	for (const TInstancedStruct<FItemFragment>& Fragment : Fragments)
	{
		if (Fragment.IsValid())
		{
			Result += Fragment.Get().PriorityOffset;
		}
	}
	return Result;
}

bool UItemDefinition::HasFragment(const UScriptStruct* Type) const
{
	if (Type)
	{
		for (const TInstancedStruct<FItemFragment>& Fragment : Fragments)
		{
			if (Fragment.IsValid() && Fragment.GetScriptStruct() == Type)
			{
				return true;
			}
		}
	}

	return false;
}

#if WITH_EDITOR
EDataValidationResult UItemDefinition::IsDataValid(FDataValidationContext& Context) const
{
	const EDataValidationResult Parent = Super::IsDataValid(Context);

	bool bHasErrors = false;
	if (DisplayName.IsEmptyOrWhitespace())
	{
		Context.AddError(INVTEXT("DisplayName is empty or whitespace."));
		bHasErrors = true;
	}

	TSet<const UScriptStruct*> FragmentTypes;
	for (int32 Index = 0; Index < Fragments.Num(); ++Index)
	{
		const TInstancedStruct<FItemFragment>& Fragment = Fragments[Index];
		if (!Fragment.IsValid())
		{
			Context.AddError(FText::Format(INVTEXT("Item fragment at [{0}] is empty."), Index));
			bHasErrors = true;
			continue;
		}

		bool bAlreadyPresent = false;
		const UScriptStruct* Type = Fragment.GetScriptStruct();
		FragmentTypes.Add(Type, &bAlreadyPresent);
		if (bAlreadyPresent)
		{
			Context.AddError(FText::Format(
				INVTEXT("Duplicate item fragment type: {0}."), Type->GetDisplayNameText()
			));
			bHasErrors = true;
		}

		if (!Fragment.Get().Validate(Context))
		{
			bHasErrors = true;
		}
	}

	return bHasErrors ? EDataValidationResult::Invalid : Parent;
}
#endif
