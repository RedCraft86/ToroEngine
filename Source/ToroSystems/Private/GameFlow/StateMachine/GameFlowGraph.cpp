// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameFlow/StateMachine/GameFlowGraph.h"
#include "GameFlow/StateMachine/GameFlowNode.h"

UGameFlowRoot::UGameFlowRoot()
{
#if WITH_EDITORONLY_DATA
	bHideFromDropDownIfRulesFail = true;
	bHideFromContextMenuIfRulesFail = true;
	ConnectionRules.AllowedInStateMachines.Emplace_GetRef(StaticClass()).bIncludeChildren = false;
	NodePlacementRules.AllowedStates.Emplace_GetRef(UGameFlowNode::StaticClass()).bIncludeChildren = true;
#endif
}

UGameFlowGraph::UGameFlowGraph()
{
	SetRootStateMachineNodeClass(UGameFlowRoot::StaticClass());
}
