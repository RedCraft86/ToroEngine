// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameFlow/StateMachine/GameFlowNode.h"
#include "GameFlow/StateMachine/GameFlowGraph.h"
#include "GameFlow/GameFlowSubsystem.h"
#include "Actors/TeleportPoint.h"

UGameFlowNode::UGameFlowNode()
{
#if WITH_EDITORONLY_DATA
	bHideFromDropDownIfRulesFail = true;
	bHideFromContextMenuIfRulesFail = true;
	ConnectionRules.AllowedInStateMachines.Emplace_GetRef(UGameFlowRoot::StaticClass()).bIncludeChildren = false;
	ConnectionRules.AllowedInboundStates.Emplace_GetRef(USMEntryStateInstance::StaticClass()).bIncludeChildren = false;
	ConnectionRules.AllowedInboundStates.Emplace_GetRef(StaticClass()).bIncludeChildren = true;
	ConnectionRules.AllowedOutboundStates.Emplace_GetRef(StaticClass()).bIncludeChildren = true;
#endif
}

void UGameFlowNode::OnStateBegin_Implementation()
{
	Super::OnStateBegin_Implementation();

	UGameFlowSubsystem* Subsystem = Cast<UGameFlowSubsystem>(GetContext());
	if (!IsValid(Subsystem))
	{
		return;
	}

	Subsystem->RequestScene(SceneProfile.LoadSynchronous(), Actions);
	Subsystem->RequestTeleport(Teleporter.LoadSynchronous(), bContinuous);
}

void UGameFlowNode::OnStateInitialized_Implementation()
{
	Super::OnStateInitialized_Implementation();

	UWorld* World = GetWorld();
	checkf(IsValid(World), TEXT("A world is required to initialize state actions."))
	Actions.Initialize(*World);
}

void UGameFlowNode::OnStateUpdate_Implementation(float DeltaSeconds)
{
	Super::OnStateUpdate_Implementation(DeltaSeconds);
	Actions.Tick(DeltaSeconds);
}

#if WITH_EDITOR
void UGameFlowNode::OnPreCompileValidate_Implementation(USMCompilerLog* CompilerLog) const
{
	Super::OnPreCompileValidate_Implementation(CompilerLog);
	if (SceneProfile.IsNull())
	{
		CompilerLog->Log(ESMCompilerLogType::Error, TEXT("Game flow states require a scene profile."));
	}
	if (Tasks.IsEmpty())
	{
		CompilerLog->Log(ESMCompilerLogType::Error, TEXT("Game flow states require at least one task."));
	}
}
#endif
