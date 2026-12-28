// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "GameplayTagContainer.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UObject/WeakObjectPtrTemplates.h"
#include "TutorialSubsystem.generated.h"

class USaveGameSubsystem;

/**
 * Tracks tutorial unlocks in the global save and requests focus in the tutorial menu.
 * Unlocks are shared across save slots.
 */
UCLASS(MinimalAPI, NotBlueprintable, BlueprintType)
class UTutorialSubsystem final : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:

	/** Unlocks a new tutorial and requests its display. Returns true if a new unlock was recorded in memory. */
	UFUNCTION(BlueprintCallable, Category = Tutorials,
		DisplayName = "Show Tutorial", meta = (WorldContext = ContextObject))
	static TOROSYSTEMS_API bool Show(const UObject* ContextObject,
		UPARAM(meta = (Categories = "Tutorial")) FGameplayTag Key);

	/** Consumes the pending tutorial focus, or returns an empty tag if no focus was requested. */
	[[nodiscard]] TOROSYSTEMS_API FGameplayTag GetFocusedTutorial();

	/** Returns unlocked tutorial tags sorted by tag name, or an empty array if the save subsystem is unavailable. */
	[[nodiscard]] TOROSYSTEMS_API TArray<FGameplayTag> GetUnlockedTutorials();

private:

	FGameplayTag FocusedTutorial;
	TWeakObjectPtr<USaveGameSubsystem> SaveSystem;

	bool ShowTutorial(const FGameplayTag& Key);
};
