// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "DetailsPanels/ToroClassCustomization.h"

class AActor;
class FReply;

/**
 * Adds a Validate action to the actor Details panel.
 * The action is available for a single selected actor instance and reports results in Map Check.
 */
class TOROEDITOR_API FToroActorCustomization : public FToroClassCustomization
{
protected:

	bool GetIsEnabled()const;
	FReply OnValidateActor() const;
	AActor* GetPrimaryActor() const;
	virtual void CustomizeDetails(IDetailLayoutBuilder& DetailBuilder) override;
};
