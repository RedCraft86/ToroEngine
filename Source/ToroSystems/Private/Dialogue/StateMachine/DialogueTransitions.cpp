// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Dialogue/StateMachine/DialogueTransitions.h"
#include "Dialogue/StateMachine/DialogueGraph.h"
#include "Dialogue/StateMachine/DialogueNodes.h"
#include "Dialogue/DialogueSubsystem.h"

UDialogueTransitionBase::UDialogueTransitionBase()
{
}

bool UDialogueTransitionBase::IsAvailable() const
{
	return Conditions.Passes(GetContext(), Operator);
}

bool UDialogueTransitionBase::CanEnterTransition_Implementation() const
{
	const UDialogueSubsystem* Dialogue = Cast<UDialogueSubsystem>(GetContext());
	return Dialogue && Dialogue->PendingTransition == GetGuid() && IsAvailable();
}

void UDialogueTransitionBase::OnTransitionEntered_Implementation()
{
	if (UDialogueSubsystem* Dialogue = Cast<UDialogueSubsystem>(GetContext()))
	{
		if (Dialogue->PendingTransition == GetGuid())
		{
			Dialogue->PendingTransition.Invalidate();
		}
	}
}

UDialogueNextTransition::UDialogueNextTransition()
{
#if WITH_EDITORONLY_DATA
	bAutoPlaceTransitionIfRulesPass = true;
	FSMNodeConnectionRule& Rule = ConnectionRules.AllowedConnections.AddDefaulted_GetRef();

	Rule.InStateMachine = FSMStateMachineClassRule(UDialogueRoot::StaticClass());
	Rule.InStateMachine.bIncludeChildren = false;

	Rule.FromState = FSMStateClassRule(UDialogueNodeBase::StaticClass());
	Rule.ToState = FSMStateClassRule(UDialogueChoiceNode::StaticClass());
	Rule.ToState.bIncludeChildren = false;
	Rule.ToState.bNOT = true;
#endif
}

UDialogueChoiceTransition::UDialogueChoiceTransition()
{
#if WITH_EDITORONLY_DATA
	bAutoPlaceTransitionIfRulesPass = true;
	FSMNodeConnectionRule& Rule = ConnectionRules.AllowedConnections.AddDefaulted_GetRef();

	Rule.InStateMachine = FSMStateMachineClassRule(UDialogueRoot::StaticClass());
	Rule.InStateMachine.bIncludeChildren = false;

	Rule.FromState = FSMStateClassRule(UDialogueNodeBase::StaticClass());
	Rule.ToState = FSMStateClassRule(UDialogueChoiceNode::StaticClass());
	Rule.ToState.bIncludeChildren = false;
#endif
}
