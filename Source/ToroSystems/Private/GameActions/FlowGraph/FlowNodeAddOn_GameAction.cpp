// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameActions/FlowGraph/FlowNodeAddOn_GameAction.h"
#include "GameActions/FlowGraph/FlowNode_RunGameActions.h"
#include "GameActions/GameActionBase.h"
#include "Engine/World.h"

UFlowNodeAddOn_GameAction::UFlowNodeAddOn_GameAction()
{
}

void UFlowNodeAddOn_GameAction::InitializeInstance()
{
	Super::InitializeInstance();
	if (!IsValid(Action))
	{
		return;
	}

	UWorld* World = GetWorld();
	if (!ensureMsgf(IsValid(World), TEXT("Game Action FlowNode add-on requires a valid world to initialize.")))
	{
		return;
	}

	Action->Initialize(*World);
	bActionInitialized = IsValid(GetFlowNode());
	if (bActionInitialized && bTicking)
	{
		StartTicker();
	}
}

void UFlowNodeAddOn_GameAction::DeinitializeInstance()
{
	bActionInitialized = false;
	StopTicker();

	Super::DeinitializeInstance();
}

void UFlowNodeAddOn_GameAction::ExecuteInput(const FName& PinName)
{
	Super::ExecuteInput(PinName);
	if (bActionInitialized && IsValid(Action))
	{
		Action->Trigger(GetFlowNode());
	}
}

EFlowAddOnAcceptResult UFlowNodeAddOn_GameAction::AcceptFlowNodeAddOnParent_Implementation(
	const UFlowNodeBase* ParentTemplate, const TArray<UFlowNodeAddOn*>&) const
{
	if (IsValid(ParentTemplate) && ParentTemplate->IsA<UFlowNode_RunGameActions>())
	{
		return EFlowAddOnAcceptResult::TentativeAccept;
	}

	return EFlowAddOnAcceptResult::Reject;
}

#if WITH_EDITOR
FString UFlowNodeAddOn_GameAction::K2_GetNodeCategory_Implementation() const
{
	return TEXT("Game");
}

FText UFlowNodeAddOn_GameAction::K2_GetNodeTitle_Implementation() const
{
	if (IsValid(Action) && IsValid(Action->GetClass()))
	{
		return Action->GetClass()->GetDisplayNameText();
	}

	return INVTEXT("No Action");
}

FText UFlowNodeAddOn_GameAction::GetNodeConfigText() const
{
	if (!IsValid(Action))
	{
		return INVTEXT("Invalid");
	}

	return bTicking ? INVTEXT("Ticking: Enabled") : INVTEXT("Ticking: Disabled");
}
#endif

void UFlowNodeAddOn_GameAction::StopTicker()
{
	if (TickHandle.IsValid())
	{
		FTSTicker::GetCoreTicker().RemoveTicker(TickHandle);
		TickHandle.Reset();
	}
}

void UFlowNodeAddOn_GameAction::StartTicker()
{
	if (!TickHandle.IsValid())
	{
		TickHandle = FTSTicker::GetCoreTicker().AddTicker(
			FTickerDelegate::CreateUObject(this, &UFlowNodeAddOn_GameAction::Tick)
		);
	}
}

bool UFlowNodeAddOn_GameAction::Tick(float DeltaTime) const
{
	if (bActionInitialized && IsValid(Action))
	{
		Action->Tick(DeltaTime);
		return true;
	}

	return false;
}
