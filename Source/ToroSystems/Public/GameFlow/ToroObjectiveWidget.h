// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UserInterface/Bases/ToroAutoWidget.h"
#include "ToroObjectiveWidget.generated.h"

class UVerticalBox;
class UCommonTextStyle;
class UGameFlowSubsystem;
class UGameFlowNode;

/**
 * Gameplay HUD widget that shows tasks for the active game flow state in tag order.
 * Tasks that require multiple completions show a count. Completed rows are dimmed.
 */
UCLASS(MinimalAPI, Abstract, Blueprintable, BlueprintType)
class UToroObjectiveWidget final : public UToroAutoWidget
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UToroObjectiveWidget();

private:

	/** Padding around each generated task row. */
	UPROPERTY(EditAnywhere, Category = Appearance)
	FMargin TextPadding;

	/** Common UI text style applied to each task row. */
	UPROPERTY(EditAnywhere, Category = Appearance)
	TSubclassOf<UCommonTextStyle> TextStyle;

	/** Required vertical box that receives the active state's task rows. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UVerticalBox> TaskContainer;

	/** Required animation played forward to reveal objectives and in reverse when flow ends. */
	UPROPERTY(Transient, meta = (BindWidgetAnim))
	TObjectPtr<UWidgetAnimation> ObjectiveAnim;

	TWeakObjectPtr<UGameFlowSubsystem> FlowSystem;

	void Update(const UGameFlowNode* State, bool bAnimate);
	void OnStateChanged(const UGameFlowNode* State);
	void OnTaskCompleted(const FGameplayTag& Task, uint8 Amount);
	UFUNCTION() void OnGameFlowFinished();

	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
};
