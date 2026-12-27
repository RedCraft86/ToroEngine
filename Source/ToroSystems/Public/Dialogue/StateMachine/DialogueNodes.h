// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "SMStateInstance.h"
#include "SMTextGraphProperty.h"
#include "GameplayTagContainer.h"
#include "GameActions/GameActionList.h"
#include "DialogueNodes.generated.h"

/**
 * A dialogue state that presents a line and offers one continue edge or a set of choices.
 */
UCLASS(Abstract, MinimalAPI, NotBlueprintable, BlueprintType, PrioritizeCategories = (Dialogue))
class UDialogueNodeBase : public USMStateInstance
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UDialogueNodeBase();

	/** Character tag used to resolve the speaker's display name. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Dialogue, meta = (Categories = "Character"))
	FGameplayTag Speaker;

	/** Full dialogue text presented on entry. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Dialogue)
	FSMTextGraphProperty Line;

	/** Actions run on entry before choices are resolved, and tick while the state is active. */
	UPROPERTY(EditAnywhere, Category = Dialogue)
	FGameActionList Actions;

	/** Returns the speaker name, falling back to a readable tag name or a missing-speaker label. */
	FText GetSpeakerName() const;

	/** Returns the evaluated line, or a placeholder if the line is blank. */
	FText GetLineText() const;

protected:

	virtual void OnStateBegin_Implementation() override;
	virtual void OnStateUpdate_Implementation(float DeltaSeconds) override;
	virtual void OnStateInitialized_Implementation() override;
#if WITH_EDITOR
	virtual void OnPreCompileValidate_Implementation(USMCompilerLog* CompilerLog) const override;
#endif
};

/**
 * A regular line reached through a continue transition or from the graph entry.
 */
UCLASS(MinimalAPI, NotBlueprintable, BlueprintType, DisplayName = "Dialogue Line")
class UDialogueLineNode final : public UDialogueNodeBase
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UDialogueLineNode();
};

/**
 * A selectable response that presents its full line after the player chooses it.
 */
UCLASS(MinimalAPI, NotBlueprintable, BlueprintType, DisplayName = "Dialogue Choice")
class UDialogueChoiceNode final : public UDialogueNodeBase
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UDialogueChoiceNode();

#if WITH_EDITORONLY_DATA

	/** Character limit for the generated label before the ellipsis. Zero enables manual editing. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Dialogue)
	uint8 AutoShortText = 10;
#endif

	/** Label displayed before selection. An empty label uses the full line. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Dialogue,
		meta = (MultiLine = false, EditCondition = "AutoShortText == 0"))
	FText ShortText;

#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif
};
