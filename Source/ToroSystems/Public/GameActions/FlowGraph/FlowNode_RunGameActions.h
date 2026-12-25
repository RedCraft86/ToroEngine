// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Nodes/FlowNode.h"
#include "FlowNode_RunGameActions.generated.h"

/**
 * Runs attached Game Action add-ons and continues through the first output on the next core ticker update.
 * Use one input at a time per runtime node instance. Each input queues a continuation, so overlapping inputs
 * can leave an earlier continuation pending when the graph loops back to this node.
 */
UCLASS(NotBlueprintable, DisplayName = "Run Game Actions")
class TOROSYSTEMS_API UFlowNode_RunGameActions final : public UFlowNode
{
	GENERATED_BODY()

public:

	UFlowNode_RunGameActions();

	virtual void ExecuteInput(const FName& PinName) override;
	virtual EFlowAddOnAcceptResult AcceptFlowNodeAddOnChild_Implementation(const UFlowNodeAddOn* AddOnTemplate,
		const TArray<UFlowNodeAddOn*>& AdditionalAddOnsToAssumeAreChildren) const override;
#if WITH_EDITOR
	virtual FString K2_GetNodeCategory_Implementation() const override;
	virtual FText K2_GetNodeTitle_Implementation() const override;
#endif
};
