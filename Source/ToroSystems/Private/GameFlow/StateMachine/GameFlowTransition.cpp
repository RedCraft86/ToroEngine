// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameFlow/StateMachine/GameFlowTransition.h"
#include "GameFlow/StateMachine/GameFlowGraph.h"
#include "GameFlow/StateMachine/GameFlowNode.h"
#include "GameFlow/GameFlowSubsystem.h"

UGameFlowTransition::UGameFlowTransition()
{
#if WITH_EDITORONLY_DATA
	bAutoPlaceTransitionIfRulesPass = true;
	FSMNodeConnectionRule& Rule = ConnectionRules.AllowedConnections.AddDefaulted_GetRef();

	Rule.InStateMachine = FSMStateMachineClassRule(UGameFlowRoot::StaticClass());
	Rule.InStateMachine.bIncludeChildren = false;

	Rule.FromState = FSMStateClassRule(UGameFlowNode::StaticClass());
	Rule.ToState = FSMStateClassRule(UGameFlowNode::StaticClass());
	Rule.ToState.bIncludeChildren = false;
#endif
}

bool UGameFlowTransition::CanEnterTransition_Implementation() const
{
	const UGameFlowSubsystem* GameFlow = Cast<UGameFlowSubsystem>(GetContext());
	const UGameFlowNode* SourceState = Cast<UGameFlowNode>(GetPreviousStateInstance());
	if (!GameFlow || !SourceState || GameFlow->CurrentFlowState != SourceState->GetGuid())
	{
		return false;
	}

	for (const TPair<FGameplayTag, FGameFlowTaskInfo>& Info : SourceState->Tasks)
	{
		if (GameFlow->GetTaskCompletion(Info.Key) < Info.Value.Requirement)
		{
			return false;
		}
	}

	return Conditions.Passes(GameFlow, Operator);
}
