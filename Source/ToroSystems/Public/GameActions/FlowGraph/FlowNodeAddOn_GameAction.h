// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Containers/Ticker.h"
#include "AddOns/FlowNodeAddOn.h"
#include "FlowNodeAddOn_GameAction.generated.h"

class UGameActionBase;

/**
 * Runs an instanced action attached to a Run Game Actions node.
 * The action initializes with the runtime Flow instance's world and receives the owning node as its instigator.
 */
UCLASS(NotBlueprintable, DisplayName = "Game Action")
class TOROSYSTEMS_API UFlowNodeAddOn_GameAction final : public UFlowNodeAddOn
{
	GENERATED_BODY()

public:

	UFlowNodeAddOn_GameAction();

	virtual void InitializeInstance() override;
	virtual void DeinitializeInstance() override;
	virtual void ExecuteInput(const FName& PinName) override;
	virtual EFlowAddOnAcceptResult AcceptFlowNodeAddOnParent_Implementation(const UFlowNodeBase* ParentTemplate,
		const TArray<UFlowNodeAddOn*>& AdditionalAddOnsToAssumeAreChildren) const override;
#if WITH_EDITOR
	virtual FString K2_GetNodeCategory_Implementation() const override;
	virtual FText K2_GetNodeTitle_Implementation() const override;
	virtual FText GetNodeConfigText() const override;
#endif

private:

	/** Ticks the initialized action on the core ticker for the lifetime of the Flow instance. */
	UPROPERTY(EditAnywhere, Category = Settings)
	bool bTicking = false;

	/** Action to initialize and run when the owning node receives input. */
	UPROPERTY(EditAnywhere, Category = Settings, Instanced)
	TObjectPtr<UGameActionBase> Action;

	bool bActionInitialized = false;
	FTSTicker::FDelegateHandle TickHandle;

	void StopTicker();
	void StartTicker();
	bool Tick(float DeltaTime) const;
};
