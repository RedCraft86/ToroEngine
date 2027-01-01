// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameFlow/GameFlowSubsystem.h"
#include "GameFlow/ToroLoadingWidget.h"
#include "GameFlow/GameFlowConfig.h"
#include "GameActions/GameActionList.h"
#include "GameFlow/StateMachine/GameFlowNode.h"
#include "GameFlow/StateMachine/GameFlowGraph.h"
#include "SaveSystem/SaveGameSubsystem.h"
#include "GameScene/GameSceneSubsystem.h"
#include "Cutscene/CutsceneSubsystem.h"
#include "Utilities/ToroUtilities.h"
#include "Utilities/ToroLogging.h"
#include "Actors/TeleportPoint.h"
#include "Misc/MessageDialog.h"
#include "LevelSequenceActor.h"
#include "NativeGameplayTags.h"
#include "Engine/World.h"
#include "TimerManager.h"

UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_GameFlowSaveIdentity, "Misc.GameFlow")

namespace GameFlowTaskTags
{
	UE_DEFINE_GAMEPLAY_TAG(Base, "Task");
}

FToroIdentity UGameFlowSubsystem::SaveIdentity = { TAG_GameFlowSaveIdentity.GetTag(), true };

UGameFlowSubsystem* UGameFlowSubsystem::Get(const UObject* Context)
{
	const UWorld* World = ToroEngine::GetWorld(Context);
	return IsValid(World) ? World->GetSubsystem<UGameFlowSubsystem>() : nullptr;
}

bool UGameFlowSubsystem::CompleteTask(FGameplayTag InTask)
{
	if (!GameFlowTaskTags::IsValid(InTask) || !IsValid(StateMachine) || !StateMachine->IsActive())
	{
		return false;
	}

	uint8& Value = TaskStates.FindOrAdd(StateMachine->GetClass()).Tasks.FindOrAdd(InTask);
	if (Value == 255)
	{
		return false;
	}

	Value++;
	OnTaskFinishedEvent.Broadcast(InTask, Value);
	return SaveState();
}

uint8 UGameFlowSubsystem::GetTaskCompletion(FGameplayTag InTask) const
{
	if (!GameFlowTaskTags::IsValid(InTask) || !IsValid(StateMachine) || !StateMachine->IsActive())
	{
		return 0;
	}

	const FGameFlowTaskList* List = TaskStates.Find(StateMachine->GetClass());
	return List ? List->Tasks.FindRef(InTask, 0) : 0;
}

bool UGameFlowSubsystem::SaveState()
{
	auto DisplayError = []()
	{
		FMessageDialog::Open(EAppMsgCategory::Error, EAppMsgType::Ok,
			INVTEXT(
				"GameFlow data was not saved properly, it is recommended that you "
				"restart the game before continuing to avoid corrupting the save data."
			), INVTEXT("GameFlow Save Error")
		);
	};

	if (!SaveSystem.IsValid())
	{
		DisplayError();
		return false;
	}

	FObjectSaveRecord* Record = SaveSystem->GetSlotted().GetObjectRecord(SaveIdentity);
	if (!Record || Record->Push(*this) != ESaveGameRecordResult::Success)
	{
		DisplayError();
		return false;
	}

	return true;
}

void UGameFlowSubsystem::DetachFlow()
{
	if (StateMachine)
	{
		StateMachine->OnStateMachineStoppedEvent.RemoveDynamic(this, &UGameFlowSubsystem::OnFlowEnded);
		StateMachine->OnStateMachineStateChangedEvent.RemoveDynamic(this, &UGameFlowSubsystem::OnFlowStateChanged);
		StateMachine = nullptr;
	}
}

void UGameFlowSubsystem::StartLevelFlow()
{
	const FGameFlowConfig* Config = FGameFlowConfig::Get(this);
	const TSubclassOf<UGameFlowGraph> GameFlowClass = Config ? Config->LevelGraph.LoadSynchronous() : nullptr;
	if (!IsValid(GameFlowClass) || GameFlowClass->HasAnyClassFlags(CLASS_Abstract))
	{
		TORO_LOG(Warning,
			TEXT("Cannot start level flow in '%s' without a valid, concrete game flow graph."),
			*GetNameSafe(GetWorld())
		);
		return;
	}

	StateMachine = NewObject<UGameFlowGraph>(this, GameFlowClass);
	if (!StateMachine)
	{
		return;
	}

	StateMachine->SetStopOnEndState(false);
	StateMachine->OnStateMachineStoppedEvent.AddDynamic(this, &UGameFlowSubsystem::OnFlowEnded);
	StateMachine->OnStateMachineStateChangedEvent.AddDynamic(this, &UGameFlowSubsystem::OnFlowStateChanged);

	StateMachine->Initialize(this);
	StateMachine->LoadFromState(FlowStates.FindRef(GameFlowClass.Get()));
	const UGameFlowGraph* StartingFlow = StateMachine.Get();
	StateMachine->Start();

	if (StateMachine.Get() == StartingFlow && !StartingFlow->IsActive())
	{
		DetachFlow();
	}
}

void UGameFlowSubsystem::UpdateStateData()
{
	if (!ActiveState.IsValid())
	{
		return;
	}

	if (const ATeleportPoint* TP = bShouldTeleport ? ActiveState->Teleporter.LoadSynchronous() : nullptr)
	{
		TP->TeleportPlayer();
	}

	SceneSystem->LoadProfile(ActiveState->SceneProfile.LoadSynchronous(),
		[State = TWeakObjectPtr(ActiveState), This = TWeakObjectPtr(this)](bool bSuccess)
		{
			if (bSuccess && State.IsValid() && This.IsValid())
			{
				State->Actions.Trigger(This.Get());
				if (This->LoadingWidget.IsValid())
				{
					This->LoadingWidget->DeactivateWidget();
					This->LoadingWidget.Reset();
				}

#if WITH_EDITOR
				const UWorld* World = This->GetWorld();
				if (This->bShouldPlayCutscene && IsValid(World))
				{
					FSoftObjectPath SequencePath = State->FirstSequence.ToSoftObjectPath();
					if (World && World->WorldType == EWorldType::PIE)
					{
						SequencePath.FixupForPIE(World->GetOutermost()->GetPIEInstanceID());
					}

					UCutsceneSubsystem::Start(World, Cast<ALevelSequenceActor>(SequencePath.ResolveObject()));
				}
#else
				if (This->bShouldPlayCutscene)
				{
					UCutsceneSubsystem::Start(This.Get(), State->FirstSequence.LoadSynchronous());
				}
#endif
			}
		}
	);
}

void UGameFlowSubsystem::StartStateChange()
{
	if (!LoadingWidget.IsValid() && bShouldTeleport)
	{
		LoadingWidget = UToroLoadingWidget::Push(this);
	}

	FTimerManager& Timer = GetWorld()->GetTimerManager();
	Timer.ClearTimer(StateChangeTimer);
	Timer.SetTimer(StateChangeTimer, this, &UGameFlowSubsystem::UpdateStateData, 1.0f, false);

	OnStateChangedEvent.Broadcast(ActiveState.Get());
}

// ReSharper disable once CppMemberFunctionMayBeConst
void UGameFlowSubsystem::OnFlowEnded(USMInstance* Instance)
{
	if (StateMachine == Instance)
	{
		OnGameFlowEndedEvent.Broadcast();
		DetachFlow();
	}
}

// ReSharper disable once CppParameterMayBeConstPtrOrRef
void UGameFlowSubsystem::OnFlowStateChanged(USMInstance* Instance, FSMStateInfo NewState, FSMStateInfo)
{
	if (Instance && NewState.Guid.IsValid())
	{
		FlowStates.Add(Instance->GetClass(), NewState.Guid);
		ActiveState = Cast<UGameFlowNode>(NewState.NodeInstance);
		if (ActiveState.IsValid())
		{
			bShouldTeleport = bFirstState || !ActiveState->bContinuous;
			bShouldPlayCutscene = bFirstState;
			bFirstState = false;

			FTimerManager& Timer = GetWorld()->GetTimerManager();
			Timer.ClearTimer(LoadingScreenTimer);
			Timer.ClearTimer(StateChangeTimer);

			Timer.SetTimer(LoadingScreenTimer, this, &UGameFlowSubsystem::StartStateChange, 0.5f, false);
		}

		SaveState();
	}
}

void UGameFlowSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);
	const FGameFlowConfig* Config = FGameFlowConfig::Get(this);
	if (Config && IsValid(Config->LevelGraph.LoadSynchronous()))
	{
		auto DisplayError = []()
		{
			FMessageDialog::Open(EAppMsgCategory::Error, EAppMsgType::Ok,
				INVTEXT(
					"GameFlow data was not loaded properly, it is recommended that you "
					"restart the game before continuing to avoid corrupting the save data."
				), INVTEXT("GameFlow Load Error")
			);
		};

		if (!SaveSystem.IsValid())
		{
			DisplayError();
			return;
		}

		const FObjectSaveRecord* Record = SaveSystem->GetSlotted().GetObjectRecord(SaveIdentity, true);
		if (Record && Record->Pull(*this) != ESaveGameRecordResult::Success)
		{
			DisplayError();
			return;
		}

		FTimerHandle StartHandle;
		InWorld.GetTimerManager().SetTimer(StartHandle,
			this, &UGameFlowSubsystem::StartLevelFlow,
			FMath::Max(Config->FlowStartDelay, 1.0f), false
		);
	}
}

void UGameFlowSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	SaveSystem = USaveGameSubsystem::Get(this);
	SceneSystem = UGameSceneSubsystem::Get(this);
}

bool UGameFlowSubsystem::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	return WorldType == EWorldType::Game || WorldType == EWorldType::PIE;
}
