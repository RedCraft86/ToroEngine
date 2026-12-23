// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Inventory/ItemFragment.h"
#if WITH_EDITOR
#include "Misc/DataValidation.h"

bool FItemFragment::Validate(FDataValidationContext& Context) const
{
	Context.AddError(INVTEXT("Invalid fragment selection."));
	return false;
}
#endif