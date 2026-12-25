// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameActions/Behaviors/GameFlowBehavior.h"
#include "Utilities/ToroLogging.h"
#include "Asset/FlowAssetParams.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "FlowSubsystem.h"
#include "FlowAsset.h"

UGameFlowBehavior::UGameFlowBehavior()
{
}

UFlowSubsystem* UGameFlowBehavior::GetFlowSubsystem() const
{
	const UWorld* World = GetWorld();
	const UGameInstance* GI = IsValid(World) ? World->GetGameInstance() : nullptr;
	return IsValid(GI) ? GI->GetSubsystem<UFlowSubsystem>() : nullptr;
}

bool UGameFlowBehavior::OnExecute(UObject* Instigator)
{
	if (!IsValid(FlowAsset) || !IsValid(Instigator))
	{
		return false;
	}

	UFlowSubsystem* FlowSystem = GetFlowSubsystem();
	if (!IsValid(FlowSystem))
	{
		return false;
	}

	const TScriptInterface<IFlowDataPinValueSupplierInterface> Params = FlowParams.ResolveFlowAssetParams();
	if (!FlowParams.AssetPtr.IsNull() && !IsValid(Params.GetObject()))
	{
		TORO_LOG(Warning, TEXT("%s could not load Flow parameters from '%s'."),
			*GetPathName(), *FlowParams.AssetPtr.ToString());
		return false;
	}

	if (UFlowAsset* NewFlow = FlowSystem->CreateRootFlow(this, FlowAsset))
	{
		NewFlow->StartFlow(Params.GetInterface());
		return true;
	}

	return false;
}

void UGameFlowBehavior::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UFlowSubsystem* FlowSystem = GetFlowSubsystem())
	{
		FlowSystem->FinishAndDeinitializeAllRootFlows(this, EFlowFinishPolicy::Keep);
	}
	Super::EndPlay(EndPlayReason);
}
