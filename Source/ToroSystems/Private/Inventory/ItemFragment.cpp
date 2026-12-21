// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Inventory/ItemFragment.h"
#if WITH_EDITOR
#include "Engine/Texture2D.h"
#include "Inventory/EquipmentActor.h"
#include "Misc/DataValidation.h"
#include "UObject/Class.h"

bool FItemFragment::Validate(FDataValidationContext& Context) const
{
	Context.AddError(INVTEXT("Invalid fragment selection."));
	return false;
}

bool FItemTextFragment::Validate(FDataValidationContext& Context) const
{
	if ((*BodyText).IsEmptyOrWhitespace() && ContentImage.IsNull())
	{
		Context.AddError(INVTEXT("ItemTextFragment requires body text or a content image."));
		return false;
	}

	if (!ContentImage.IsNull() && !ContentImage.LoadSynchronous())
	{
		Context.AddError(INVTEXT("ItemTextFragment content image could not be loaded."));
		return false;
	}

	return true;
}

bool FItemEquipmentFragment::Validate(FDataValidationContext& Context) const
{
	const UClass* LoadedClass = EquipmentClass.LoadSynchronous();
	if (!LoadedClass || LoadedClass->HasAnyClassFlags(CLASS_Abstract))
	{
		Context.AddError(INVTEXT("ItemEquipmentFragment requires a valid, concrete equipment class."));
		return false;
	}
	return true;
}
#endif
