// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Dialogue/DialogueSubsystem.h"
#include "Dialogue/ToroDialogueWidget.h"
#include "Dialogue/StateMachine/DialogueGraph.h"
#include "Dialogue/StateMachine/DialogueNodes.h"
#include "Dialogue/StateMachine/DialogueTransitions.h"
#include "SaveSystem/SaveGameSubsystem.h"
#include "Utilities/ToroUtilities.h"
#include "Templates/UnrealTemplate.h"
#include "Misc/MessageDialog.h"
#include "NativeGameplayTags.h"
#include "Engine/World.h"

UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_SaveIdentity, "Misc.Dialogues")

FToroIdentity UDialogueSubsystem::SaveIdentity = { TAG_SaveIdentity.GetTag(), true };

UDialogueSubsystem::UDialogueSubsystem()
{
}

EDialogueResultType UDialogueSubsystem::Start(const UObject* ContextObject, TSubclassOf<UDialogueGraph> Dialogue)
{
	const UWorld* World = ToroEngine::GetWorld(ContextObject);
	if (!IsValid(World))
	{
		return EDialogueResultType::InvalidContext;
	}

	UDialogueSubsystem* Subsystem = World->GetSubsystem<UDialogueSubsystem>();
	if (!IsValid(Subsystem))
	{
		return EDialogueResultType::InvalidContext;
	}

	if (IsValid(Subsystem->StateMachine))
	{
		return EDialogueResultType::DialoguePlaying;
	}
	if (!IsValid(Dialogue) || Dialogue->HasAnyClassFlags(CLASS_Abstract))
	{
		return EDialogueResultType::InvalidDialogue;
	}

	UToroDialogueWidget* Widget = UToroDialogueWidget::Push(World);
	if (!IsValid(Widget))
	{
		return EDialogueResultType::InvalidWidget;
	}

	const EDialogueResultType Result = Subsystem->OpenDialogue(Dialogue);
	if (Result != EDialogueResultType::Success)
	{
		Widget->DeactivateWidget();
	}

	return Result;
}

bool UDialogueSubsystem::IsDialogueSeen(TSubclassOf<UDialogueGraph> Dialogue) const
{
	return IsValid(Dialogue) && SeenDialogues.Contains(Dialogue.Get());
}

bool UDialogueSubsystem::IsChoiceTaken(const FGuid& TransitionId) const
{
	return TransitionId.IsValid() && ChoicesTaken.Contains(TransitionId);
}

bool UDialogueSubsystem::SubmitInput(const FGuid& PromptId, const FGuid& TransitionId)
{
	if (bSubmitting || !PromptId.IsValid() || PromptId != CurrentPrompt.Id
		|| !IsValid(StateMachine) || !StateMachine->IsActive())
	{
		return false;
	}

	TGuardValue<bool> Submitting(bSubmitting, true);
	if (!TransitionId.IsValid())
	{
		StateMachine->Stop();
		return true;
	}

	auto* Transition = Cast<UDialogueTransitionBase>(StateMachine->GetTransitionInstanceByGuid(TransitionId));
	if (!Transition)
	{
		return false;
	}

	const USMStateInstance_Base* Source = Transition->GetPreviousStateInstance();
	if (!Source || !Source->IsActive())
	{
		return false;
	}


	PendingTransition = TransitionId;
	const UDialogueGraph* SubmittingGraph = StateMachine.Get();
	const bool bTaken = Transition->EvaluateFromManuallyBoundEvent();
	if (StateMachine.Get() == SubmittingGraph)
	{
		PendingTransition.Invalidate();
		if (bTaken)
		{
			ChoicesTaken.Add(TransitionId);
		}
		else if (!Transition->IsAvailable())
		{
			PresentNode(Cast<UDialogueNodeBase>(Source));
		}
	}

	return bTaken;
}

// ReSharper disable once CppParameterMayBeConstPtrOrRef
void UDialogueSubsystem::OnDialogueEnded(USMInstance* Instance)
{
	if (!Instance || Instance != StateMachine.Get())
	{
		return;
	}

	Instance->OnStateMachineStoppedEvent.RemoveAll(this);

	SeenDialogues.Add(Instance->GetClass());
	FObjectSaveRecord* Record = SaveSystem.IsValid() ? SaveSystem->GetSlotted().GetObjectRecord(SaveIdentity) : nullptr;
	if (!Record || Record->Push(*this) != ESaveGameRecordResult::Success)
	{
		FMessageDialog::Open(EAppMsgCategory::Error, EAppMsgType::Ok,
			INVTEXT(
				"Seen Dialogue data was not saved properly, it is recommended that you "
				"restart the game before continuing to avoid any more data losses."
			), INVTEXT("Dialogue Save Error")
		);
	}

	CurrentPrompt = {};
	StateMachine = nullptr;
	PendingTransition.Invalidate();
	ChoicesTaken.Empty();
	OnClosedEvent.Broadcast();
}

void UDialogueSubsystem::PresentNode(const UDialogueNodeBase* Node)
{
	if (!IsValid(Node) || !IsValid(StateMachine) || !StateMachine->IsActive()
		|| Node->GetStateMachineInstance(true) != StateMachine)
	{
		return;
	}

	CurrentPrompt = {};
	CurrentPrompt.Id = Node->GetGuid();
	CurrentPrompt.Speaker = Node->GetSpeakerName();
	CurrentPrompt.Line = Node->GetLineText();

	TArray<USMTransitionInstance*> Outgoing;
	Node->GetOutgoingTransitions(Outgoing, false);

	for (USMTransitionInstance* Edge : Outgoing)
	{
		const UDialogueTransitionBase* Transition = Cast<UDialogueTransitionBase>(Edge);
		if (!Transition || !Transition->IsAvailable())
		{
			continue;
		}

		const FGuid& Id = Transition->GetGuid();
		if (!Id.IsValid())
		{
			continue;
		}

		if (CurrentPrompt.Choices.IsEmpty() && Transition->IsA<UDialogueNextTransition>())
		{
			CurrentPrompt.ContinueId = Id;
			break;
		}

		if (Transition->IsA<UDialogueChoiceTransition>())
		{
			if (const UDialogueChoiceNode* Choice = Cast<UDialogueChoiceNode>(Transition->GetNextStateInstance()))
			{
				const FText& Label = Choice->ShortText.IsEmpty() ? Choice->GetLineText() : Choice->ShortText;
				CurrentPrompt.Choices.Add({Id, Label});
			}
		}
	}

	OnPromptChangedEvent.Broadcast(CurrentPrompt);
}

EDialogueResultType UDialogueSubsystem::OpenDialogue(TSubclassOf<UDialogueGraph> Dialogue)
{
	if (IsValid(StateMachine))
	{
		return EDialogueResultType::DialoguePlaying;
	}

	StateMachine = NewObject<UDialogueGraph>(this, Dialogue);
	if (!StateMachine)
	{
		return EDialogueResultType::StateMachineError;
	}

	StateMachine->SetStopOnEndState(false);
	StateMachine->OnStateMachineStoppedEvent.AddDynamic(this, &UDialogueSubsystem::OnDialogueEnded);
	StateMachine->Initialize(this);
	StateMachine->Start();

	if (!IsValid(StateMachine) || !StateMachine->IsActive() || !CurrentPrompt.Id.IsValid())
	{
		if (IsValid(StateMachine))
		{
			StateMachine->OnStateMachineStoppedEvent.RemoveAll(this);
			StateMachine->Stop();
		}

		StateMachine = nullptr;
		CurrentPrompt = {};
		PendingTransition.Invalidate();
		ChoicesTaken.Empty();

		return EDialogueResultType::StateMachineError;
	}

	return EDialogueResultType::Success;
}

void UDialogueSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);

	const FObjectSaveRecord* Record = SaveSystem.IsValid()
		? SaveSystem->GetSlotted().GetObjectRecord(SaveIdentity, true)
		: nullptr;

	if (Record && Record->Pull(*this) != ESaveGameRecordResult::Success)
	{
		FMessageDialog::Open(EAppMsgCategory::Error, EAppMsgType::Ok,
			INVTEXT(
				"Seen Dialogue data was not loaded properly, it is recommended that you "
				"restart the game before continuing to avoid soft-locking objectives."
			), INVTEXT("Dialogue Load Error")
		);
	}
}

void UDialogueSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	SaveSystem = USaveGameSubsystem::Get(this);
}

bool UDialogueSubsystem::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	return WorldType == EWorldType::Game || WorldType == EWorldType::PIE;
}
