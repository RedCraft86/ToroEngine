// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UserInterface/Bases/ToroAutoWidget.h"
#include "ToroObjectiveWidget.generated.h"

class UTextBlock;
class UVerticalBox;
class UCommonTextStyle;
class UGameFlowSubsystem;
class UGameFlowNode;

UCLASS(MinimalAPI, Abstract, Blueprintable, BlueprintType)
class UToroObjectiveWidget final : public UToroAutoWidget
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UToroObjectiveWidget();

private:

	UPROPERTY(EditAnywhere, Category = Appearance)
	FMargin TextPadding;

	UPROPERTY(EditAnywhere, Category = Appearance)
	TSubclassOf<UCommonTextStyle> TextStyle;

	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UVerticalBox> TaskContainer;

	UPROPERTY(Transient, meta = (BindWidgetAnim))
	TObjectPtr<UWidgetAnimation> ObjectiveAnim;

	TWeakObjectPtr<UGameFlowSubsystem> FlowSystem;

	void Update(const UGameFlowNode* State, bool bAnimate);
	void OnStateChanged(const UGameFlowNode* State);
	void OnTaskCompleted(const FGameplayTag& Task, uint8 Amount);
	UFUNCTION() void OnGameFlowFinished();

	virtual void NativeConstruct() override;
};
