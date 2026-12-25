// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameActions/FlowGraph/FlowNode_RunGameActions.h"
#include "GameActions/FlowGraph/FlowNodeAddOn_GameAction.h"
#include "Containers/Ticker.h"

UFlowNode_RunGameActions::UFlowNode_RunGameActions()
{
}

void UFlowNode_RunGameActions::ExecuteInput(const FName& PinName)
{
	Super::ExecuteInput(PinName);
	ExecuteOnGameThread(TEXT("ContinueFlowGameActions"), [WeakThis = TWeakObjectPtr(this)]()
	{
		if (WeakThis.IsValid() && WeakThis->GetActivationState() == EFlowNodeState::Active)
		{
			WeakThis->TriggerFirstOutput(true);
		}
	});
}

EFlowAddOnAcceptResult UFlowNode_RunGameActions::AcceptFlowNodeAddOnChild_Implementation(
	const UFlowNodeAddOn* AddOnTemplate, const TArray<UFlowNodeAddOn*>&) const
{
	if (IsValid(AddOnTemplate) && AddOnTemplate->IsA<UFlowNodeAddOn_GameAction>())
	{
		return EFlowAddOnAcceptResult::TentativeAccept;
	}

	return EFlowAddOnAcceptResult::Reject;
}

#if WITH_EDITOR
FString UFlowNode_RunGameActions::K2_GetNodeCategory_Implementation() const
{
	return TEXT("Game");
}

FText UFlowNode_RunGameActions::K2_GetNodeTitle_Implementation() const
{
	return FText::Format(INVTEXT("Run Game Actions ({0})"), GetFlowNodeAddOnChildren().Num());
}
#endif
