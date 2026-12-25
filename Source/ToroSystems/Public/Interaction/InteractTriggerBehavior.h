// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Behaviors/Triggers/TriggerBehaviorBase.h"
#include "InteractTriggerBehavior.generated.h"

/**
 * Receives interactions and provides prompt text for the interaction target.
 * Uses the base trigger's hold duration and start limit.
 */
UCLASS(MinimalAPI, NotBlueprintable, ClassGroup = (Behaviors), meta = (BlueprintSpawnableComponent))
class UInteractTriggerBehavior final : public UTriggerBehaviorBase
{
	GENERATED_BODY()

	friend class UInteractionBehavior;

public:

	DECLARE_DELEGATE_RetVal(FText, FGetTriggerTextDelegate)

	TOROSYSTEMS_API UInteractTriggerBehavior();

	/** Returns the resolved interaction prompt, prefixed with a hold hint when a hold is required. */
	UFUNCTION(BlueprintPure, Category = Behavior)
	[[nodiscard]] TOROSYSTEMS_API FText GetDisplayText() const;

	/** Binds a provider for custom prompt text. An empty or whitespace-only result uses the fallback. */
	[[nodiscard]] FGetTriggerTextDelegate::RegistrationType& OnGetTriggerText()
	{
		return OnGetTriggerTextDelegate;
	}

protected:

	/** Prompt used when there is no provider or its result is blank. */
	UPROPERTY(EditAnywhere, Category = Settings)
	FText FallbackText;

	FGetTriggerTextDelegate OnGetTriggerTextDelegate;
};
