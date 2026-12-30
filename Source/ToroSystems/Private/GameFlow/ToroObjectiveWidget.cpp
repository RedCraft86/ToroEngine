// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameFlow/ToroObjectiveWidget.h"
#include "GameFlow/GameFlowSubsystem.h"
#include "GameFlow/StateMachine/GameFlowNode.h"
#include "GameWorld/WorldTypeTags.h"
#include "UserInterface/Styles/ToroTextStyles.h"
#include "Components/VerticalBoxSlot.h"
#include "Components/VerticalBox.h"
#include "Blueprint/WidgetTree.h"
#include "CommonTextBlock.h"

UToroObjectiveWidget::UToroObjectiveWidget()
	: TextPadding(0.0f, 4.0f)
	, TextStyle(UToroTextStyleHud::StaticClass())
{
	AutoLayer = EToroWidgetLayer::Gameplay;
	AutoWorlds.AddTagFast(WorldTypeTags::Gameplay.GetTag());
}

void UToroObjectiveWidget::Update(const UGameFlowNode* State, bool bAnimate)
{
	if (IsValid(State) && FlowSystem.IsValid())
	{
		TaskContainer->ClearChildren();
		TArray<TPair<FGameplayTag, FGameFlowTaskInfo>> Tasks;

		Tasks.Reserve(State->Tasks.Num());
		for (const TPair<FGameplayTag, FGameFlowTaskInfo>& Task : State->Tasks)
		{
			Tasks.Add(Task);
		}

		Tasks.Sort([](
			const TPair<FGameplayTag, FGameFlowTaskInfo>& A,
			const TPair<FGameplayTag, FGameFlowTaskInfo>& B)
		{
			return A.Key.ToString().Compare(B.Key.ToString()) < 0;
		});

		for (const TPair<FGameplayTag, FGameFlowTaskInfo>& Task : Tasks)
		{
			const uint8 Required = Task.Value.Requirement;
			const uint8 Current = FlowSystem->GetTaskCompletion(Task.Key);

			UCommonTextBlock* TextBlock = WidgetTree->ConstructWidget<UCommonTextBlock>();
			TextBlock->SetJustification(ETextJustify::Left);
			TextBlock->SetIsEnabled(Current < Required);
			TextBlock->SetStyle(TextStyle);
			TextBlock->SetText(Required > 1
				? FText::Format(INVTEXT("- {0} ({1}/{2})"), Task.Value.DisplayName, Current, Required)
				: FText::Format(INVTEXT("- {0}"), Task.Value.DisplayName)
			);

			UVerticalBoxSlot* TextSlot = Cast<UVerticalBoxSlot>(TaskContainer->AddChild(TextBlock));
			TextSlot->SetPadding(TextPadding);
		}

		if (bAnimate)
		{
			PlayAnimation(ObjectiveAnim);
		}
	}
	else
	{
		PlayAnimationReverse(ObjectiveAnim);
	}
}

void UToroObjectiveWidget::OnStateChanged(const UGameFlowNode* State)
{
	Update(State, true);
}

void UToroObjectiveWidget::OnTaskCompleted(const FGameplayTag&, uint8)
{
	if (FlowSystem.IsValid())
	{
		Update(FlowSystem->GetActiveState(), false);
	}
}

void UToroObjectiveWidget::OnGameFlowFinished()
{
	Update(nullptr, true);
}

void UToroObjectiveWidget::NativeConstruct()
{
	Super::NativeConstruct();
	FlowSystem = UGameFlowSubsystem::Get(this);
	if (!FlowSystem.IsValid())
	{
		Update(nullptr, true);
		return;
	}

	FlowSystem->OnStateChanged().RemoveAll(this);
	FlowSystem->OnStateChanged().AddUObject(this, &UToroObjectiveWidget::OnStateChanged);

	FlowSystem->OnTaskFinished().RemoveAll(this);
	FlowSystem->OnTaskFinished().AddUObject(this, &UToroObjectiveWidget::OnTaskCompleted);

	FlowSystem->OnGameFlowEnded().RemoveDynamic(this, &UToroObjectiveWidget::OnGameFlowFinished);
	FlowSystem->OnGameFlowEnded().AddDynamic(this, &UToroObjectiveWidget::OnGameFlowFinished);

	OnStateChanged(FlowSystem->GetActiveState());
}

void UToroObjectiveWidget::NativeDestruct()
{
	if (UGameFlowSubsystem* Subsystem = FlowSystem.Get())
	{
		Subsystem->OnStateChanged().RemoveAll(this);
		Subsystem->OnTaskFinished().RemoveAll(this);
		Subsystem->OnGameFlowEnded().RemoveDynamic(this, &UToroObjectiveWidget::OnGameFlowFinished);
	}
	FlowSystem.Reset();
	Super::NativeDestruct();
}
