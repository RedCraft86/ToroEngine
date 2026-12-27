// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Templates/SubclassOf.h"
#include "UObject/SoftObjectPtr.h"
#include "DataTypes/ToroIdentity.h"
#include "Subsystems/WorldSubsystem.h"
#include "DialogueSubsystem.generated.h"

class USMInstance;
class UDialogueGraph;
class UDialogueNodeBase;
class UDialogueTransitionBase;
class USaveGameSubsystem;

/** A selectable dialogue response and the transition it takes. */
struct FDialoguePromptChoice
{
	/** Transition submitted when this response is selected. */
	FGuid TransitionId;

	/** Text shown for this choice. */
	FText Label;
};

/** Current dialogue line and the inputs available to advance it. */
struct FDialoguePrompt
{
	/** Node ID required when submitting input for this prompt. */
	FGuid Id;

	/** Display name of the speaker. */
	FText Speaker;

	/** Dialogue text to present. */
	FText Line;

	/** Available responses. An empty array uses the continue button. */
	TArray<FDialoguePromptChoice> Choices;

	/** Transition to use on continue, or an invalid ID to end the dialogue. */
	FGuid ContinueId;
};

/** Result of an attempt to open a dialogue. */
UENUM(BlueprintType)
enum class EDialogueResultType : uint8
{
	/** The first prompt is ready. */
	Success,

	/** The context has no dialogue subsystem. */
	InvalidContext,

	/** The dialogue widget could not be added to the HUD. */
	InvalidWidget,

	/** The requested graph class is missing or abstract. */
	InvalidDialogue,

	/** The graph failed to start and present a prompt. */
	StateMachineError,

	/** A dialogue is already open in this world. */
	DialoguePlaying
};

/**
 * Runs one dialogue graph at a time in a game world.
 * Publishes prompts for the UI and records closed dialogues in the active slot's save data.
 */
UCLASS(MinimalAPI, NotBlueprintable, BlueprintType)
class UDialogueSubsystem final : public UWorldSubsystem
{
	GENERATED_BODY()

	friend class UDialogueNodeBase;
	friend class UDialogueTransitionBase;

public:

	DECLARE_EVENT_OneParam(UDialogueSubsystem, FOnDialoguePromptChanged, const FDialoguePrompt&);
	DECLARE_EVENT(UDialogueSubsystem, FOnDialogueClosed);

	TOROSYSTEMS_API UDialogueSubsystem();

	/** Opens the dialogue UI and starts an instance of the supplied graph class. */
	UFUNCTION(BlueprintCallable, Category = Dialogues,
		DisplayName = "Start Dialogue", meta = (WorldContext = ContextObject))
	static TOROSYSTEMS_API EDialogueResultType Start(const UObject* ContextObject,
		UPARAM(meta = (AllowAbstract = false)) TSubclassOf<UDialogueGraph> Dialogue);

	/** Returns whether a dialogue of this class has been closed in the current save slot. */
	UFUNCTION(BlueprintPure, Category = Dialogues)
	[[nodiscard]] TOROSYSTEMS_API bool IsDialogueSeen(
		UPARAM(meta = (AllowAbstract = false)) TSubclassOf<UDialogueGraph> Dialogue) const;

	/** Returns whether this choice's transition was taken during the current dialogue. */
	[[nodiscard]] TOROSYSTEMS_API bool IsChoiceTaken(const FGuid& TransitionId) const;

	/** Submits input for the current prompt. An invalid transition ID ends the dialogue. */
	TOROSYSTEMS_API bool SubmitInput(const FGuid& PromptId, const FGuid& TransitionId);

	/** Returns the current prompt, with an invalid ID when no prompt is active. */
	[[nodiscard]] const FDialoguePrompt& GetCurrentPrompt() const
	{
		return CurrentPrompt;
	}

	/** Registers listeners for new and refreshed prompts. */
	[[nodiscard]] FOnDialoguePromptChanged::RegistrationType& OnPromptChanged()
	{
		return OnPromptChangedEvent;
	}

	/** Registers listeners notified after the dialogue closes and its prompt is cleared. */
	[[nodiscard]] FOnDialogueClosed::RegistrationType& OnClosed()
	{
		return OnClosedEvent;
	}

private:

	static FToroIdentity SaveIdentity;

	UPROPERTY(SaveGame)
	TSet<TSoftClassPtr<UDialogueGraph>> SeenDialogues;

	UPROPERTY(Transient)
	TObjectPtr<UDialogueGraph> StateMachine;

	bool bSubmitting = false;
	FGuid PendingTransition;
	TSet<FGuid> ChoicesTaken;
	FDialoguePrompt CurrentPrompt;
	TWeakObjectPtr<USaveGameSubsystem> SaveSystem;
	FOnDialoguePromptChanged OnPromptChangedEvent;
	FOnDialogueClosed OnClosedEvent;

	UFUNCTION()
	void OnDialogueEnded(USMInstance* Instance);
	void PresentNode(const UDialogueNodeBase* Node);
	EDialogueResultType OpenDialogue(TSubclassOf<UDialogueGraph> Dialogue);

	virtual void OnWorldBeginPlay(UWorld& InWorld) override;
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;
};
