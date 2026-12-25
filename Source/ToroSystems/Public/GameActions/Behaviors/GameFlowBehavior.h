// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Asset/FlowAssetParamsTypes.h"
#include "Behaviors/Actions/ActionBehaviorBase.h"
#include "GameFlowBehavior.generated.h"

class UFlowAsset;
class UFlowSubsystem;

/**
 * Starts a root Flow when the required trigger on the same actor fires.
 * Finishes and deinitializes its root Flow instances when the behavior ends play.
 */
UCLASS(MinimalAPI, NotBlueprintable, ClassGroup = (Behaviors), meta = (BlueprintSpawnableComponent))
class UGameFlowBehavior final : public UActionBehaviorBase
{
	GENERATED_BODY()

public:

	UGameFlowBehavior();

protected:

	/** Flow asset used as the template for the runtime root instance. */
	UPROPERTY(EditAnywhere, Category = Settings)
	TObjectPtr<UFlowAsset> FlowAsset;

	/** Optional asset supplying graph inputs. If a configured asset fails to load, the Flow does not start. */
	UPROPERTY(EditAnywhere, Category = Settings)
	FFlowAssetParamsPtr FlowParams;

	UFlowSubsystem* GetFlowSubsystem() const;
	virtual bool OnExecute(UObject* Instigator) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
};
