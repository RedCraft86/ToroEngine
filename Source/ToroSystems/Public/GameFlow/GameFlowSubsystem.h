// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Containers/Map.h"
#include "UObject/SoftObjectPtr.h"
#include "UObject/WeakObjectPtrTemplates.h"
#include "NativeGameplayTags.h"
#include "GameplayTagContainer.h"
#include "DataTypes/ToroIdentity.h"
#include "Subsystems/WorldSubsystem.h"
#include "GameFlowSubsystem.generated.h"

struct FSMStateInfo;
struct FGameActionList;
class UGameFlowNode;
class UGameFlowGraph;
class UToroLoadingWidget;
class USaveGameSubsystem;
class UGameSceneSubsystem;
class USceneProfile;
class ATeleportPoint;
class USMInstance;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGameFlowEnded);

namespace GameFlowTaskTags
{
	TOROSYSTEMS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Base);

	[[nodiscard]] inline bool IsValid(const FGameplayTag& InTag)
	{
		return InTag.IsValid()
			&& InTag != Base.GetTag()
			&& InTag.MatchesTag(Base.GetTag());
	}
}

USTRUCT()
struct TOROSYSTEMS_API FGameFlowTaskList final
{
	GENERATED_BODY()

	UPROPERTY(SaveGame)
	TMap<FGameplayTag, uint8> Tasks;
};

/**
 * Runs the level's configured game flow in game and PIE worlds.
 * Restores the graph's saved state and task counts from the active slot.
 * Updates the slot cache as progression changes so it is included in subsequent slot saves.
 */
UCLASS(MinimalAPI, NotBlueprintable, BlueprintType)
class UGameFlowSubsystem final : public UWorldSubsystem
{
	GENERATED_BODY()

	friend class UGameFlowNode;
	friend class UGameFlowTransition;

public:

	DECLARE_MULTICAST_DELEGATE_OneParam(FOnStateChanged, const UGameFlowNode*);
	DECLARE_MULTICAST_DELEGATE_TwoParams(FOnTaskFinished, const FGameplayTag&, uint8);

	/** Returns the game flow subsystem for the context's world, or null if unavailable. */
	[[nodiscard]] static TOROSYSTEMS_API UGameFlowSubsystem* Get(const UObject* Context);

	/**
	 * Adds one completion for the task in the active graph, up to 255.
	 * Returns true if the count increased and the slot cache was updated.
	 * If updating the cache fails, the increased count remains in memory.
	 */
	UFUNCTION(BlueprintCallable, Category = GameFlow)
	TOROSYSTEMS_API bool CompleteTask(UPARAM(meta = (Categories = "Task")) FGameplayTag InTask);

	/** Returns the task's completion count for the active graph, or zero if unavailable. */
	UFUNCTION(BlueprintCallable, Category = GameFlow)
	TOROSYSTEMS_API uint8 GetTaskCompletion(UPARAM(meta = (Categories = "Task")) FGameplayTag InTask) const;

	/** Returns the currently active node/state in the game flow. */
	[[nodiscard]] const UGameFlowNode* GetActiveState() const
	{
		return ActiveState.Get();
	}

	/** Gives native callers access to the event fired when the level flow stops. */
	[[nodiscard]] FOnGameFlowEnded& OnGameFlowEnded()
	{
		return OnGameFlowEndedEvent;
	}

	/** Broadcasts the state that the game flow has transitioned to. */
	[[nodiscard]] FOnStateChanged::RegistrationType& OnStateChanged()
	{
		return OnStateChangedEvent;
	}

	/** Broadcasts the task tag and new count after an increment, before updating the slot cache. */
	[[nodiscard]] FOnTaskFinished::RegistrationType& OnTaskFinished()
	{
		return OnTaskFinishedEvent;
	}

private:

	static FToroIdentity SaveIdentity;

	/** Fires when the active level flow stops. */
	UPROPERTY(BlueprintAssignable)
	FOnGameFlowEnded OnGameFlowEndedEvent;

	UPROPERTY(SaveGame)
	TMap<TSoftClassPtr<UGameFlowGraph>, FGuid> FlowStates;

	UPROPERTY(SaveGame)
	TMap<TSoftClassPtr<UGameFlowGraph>, FGameFlowTaskList> TaskStates;

	UPROPERTY(Transient)
	TObjectPtr<UGameFlowGraph> StateMachine;

	bool bFirstState = true;
	bool bShouldTeleport = true;
	bool bShouldPlayCutscene = true;
	TWeakObjectPtr<UToroLoadingWidget> LoadingWidget;
	TWeakObjectPtr<const UGameFlowNode> ActiveState;
	TWeakObjectPtr<USaveGameSubsystem> SaveSystem;
	TWeakObjectPtr<UGameSceneSubsystem> SceneSystem;
	FOnStateChanged OnStateChangedEvent;
	FOnTaskFinished OnTaskFinishedEvent;
	FTimerHandle LoadingScreenTimer;
	FTimerHandle StateChangeTimer;

	bool SaveState();
	void DetachFlow();
	void StartLevelFlow();
	void UpdateStateData();
	void StartLoadingScreen();

	UFUNCTION() void OnFlowEnded(USMInstance* Instance);
	UFUNCTION() void OnFlowStateChanged(USMInstance* Instance, FSMStateInfo NewState, FSMStateInfo PreviousState);

	virtual void OnWorldBeginPlay(UWorld& InWorld) override;
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;
};
