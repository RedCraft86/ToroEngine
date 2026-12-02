// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "ToroActorCustomization.h"

/**
 * Filters the Details categories for character instances when this is the primary customization.
 * Subclasses can extend the category allowlist through GetAllowedCategories. Class metadata can
 * also show or prioritize categories, subject to the class's hidden-category rules.
 * Includes the actor validation action.
 */
class TOROEDITOR_API FToroCharacterCustomization : public FToroActorCustomization
{
protected:

	virtual TSet<FName> GetAllowedCategories();
	virtual void CustomizeDetails(IDetailLayoutBuilder& DetailBuilder) override;
};
