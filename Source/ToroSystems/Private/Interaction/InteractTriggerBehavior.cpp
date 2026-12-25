// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Interaction/InteractTriggerBehavior.h"

UInteractTriggerBehavior::UInteractTriggerBehavior()
	: FallbackText(INVTEXT("Interact"))
{
}

FText UInteractTriggerBehavior::GetDisplayText() const
{
	FText DisplayText = FallbackText;
	if (OnGetTriggerTextDelegate.IsBound())
	{
		DisplayText = OnGetTriggerTextDelegate.Execute();
	}

	return HoldTime > 0.0f 
		? FText::Format(INVTEXT("(Hold) {0}"), DisplayText)
		: DisplayText;
}
