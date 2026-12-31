// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "SMStateInstance.h"
#include "GameplayTagContainer.h"
#include "UObject/SoftObjectPtr.h"
#include "GameActions/GameActionList.h"
#include "GameFlowNode.generated.h"

class USceneProfile;
class ATeleportPoint;
class ALevelSequenceActor;

/**
 * Describes a task and its completion requirement for a game flow state.
 */
USTRUCT(BlueprintInternalUseOnly)
struct TOROSYSTEMS_API FGameFlowTaskInfo final
{
	GENERATED_BODY()

	/** Display label for the task. */
	UPROPERTY(EditAnywhere, Category = Task)
	FText DisplayName;

	/** Minimum completion count required before the state can advance. */
	UPROPERTY(EditAnywhere, Category = Task, meta = (ClampMin = 1, UIMin = 1))
	uint8 Requirement = 1;
};

/**
 * A level game flow state with optional entry actions and a player teleport.
 * Outgoing game flow transitions require the state's tasks to meet their completion thresholds.
 */
UCLASS(MinimalAPI, NotBlueprintable, BlueprintType, PrioritizeCategories = (GameFlow))
class UGameFlowNode final : public USMStateInstance
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UGameFlowNode();

	/** Image used when a loading screen goes active. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = GameFlow)
	TSoftObjectPtr<UTexture2D> LoadingImage;

	/** Required scene profile for this state. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = GameFlow)
	TSoftObjectPtr<USceneProfile> SceneProfile;

	/** Sequence to play when this is the first state of the session. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = GameFlow)
	TSoftObjectPtr<ALevelSequenceActor> FirstSequence;

	/** Optional destination for the player when entering this state. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = GameFlow)
	TSoftObjectPtr<ATeleportPoint> Teleporter;

	/** Skips this state's entry teleport if the game flow has already requested a teleport. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = GameFlow)
	bool bContinuous;

	/** Task completion requirements for leaving this state, keyed by task tag. */
	UPROPERTY(EditAnywhere, Category = GameFlow, meta = (Categories = "Task"))
	TMap<FGameplayTag, FGameFlowTaskInfo> Tasks;

	/** Triggered after the scene profile has finished loading. Ticked while the state is active. */
	UPROPERTY(EditAnywhere, Category = GameFlow)
	FGameActionList Actions;

private:

	virtual void OnStateInitialized_Implementation() override;
	virtual void OnStateUpdate_Implementation(float DeltaSeconds) override;
#if WITH_EDITOR
	virtual void OnPreCompileValidate_Implementation(USMCompilerLog* CompilerLog) const override;
#endif
};
