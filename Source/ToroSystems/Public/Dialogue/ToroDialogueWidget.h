// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Layout/Margin.h"
#include "Engine/TimerHandle.h"
#include "Templates/SubclassOf.h"
#include "UserInterface/Bases/ToroMenuWidget.h"
#include "ToroDialogueWidget.generated.h"

class UTextBlock;
class UPanelWidget;
class UWidgetAnimation;
class UToroRichTextBlock;
class UDialogueSubsystem;
class UCommonButtonStyle;
class UCommonButtonBase;
struct FDialoguePrompt;

/**
 * Presents dialogue prompts and submits continue or choice input.
 * The widget closes when the dialogue subsystem ends the conversation.
 */
UCLASS(MinimalAPI, Abstract, Blueprintable, BlueprintType)
class UToroDialogueWidget final : public UToroMenuWidget
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UToroDialogueWidget();

	/** Adds the configured dialogue widget to the HUD, or returns null on failure. */
	UFUNCTION(BlueprintCallable, Category = UserInterface,
		DisplayName = "Push Dialogue Menu", meta = (WorldContext = ContextObject))
	static TOROSYSTEMS_API UToroDialogueWidget* Push(const UObject* ContextObject);

private:

	/** Seconds before Continue becomes available on prompts without choices. */
	UPROPERTY(EditDefaultsOnly, Category = Dialogue, meta = (ClampMin = 0.0f))
	float NextLineDelay = 0.25f;

	/** Padding for each generated choice button. */
	UPROPERTY(EditDefaultsOnly, Category = Dialogue)
	FMargin ChoiceButtonPadding;

	/** Style for generated choice buttons. */
	UPROPERTY(EditDefaultsOnly, Category = Dialogue)
	TSubclassOf<UCommonButtonStyle> ChoiceButtonStyle;

	/** Displays the current speaker's name. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UTextBlock> SpeakerName;

	/** Displays the current dialogue line. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UToroRichTextBlock> LineText;

	/** Advances or ends a prompt that has no choices. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> NextLineButton;

	/** Holds the buttons generated for the current choices. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UPanelWidget> ChoiceContainer;

	/** Plays each time a prompt is presented. */
	UPROPERTY(Transient, meta = (BindWidgetAnim))
	TObjectPtr<UWidgetAnimation> DialogueAnimation;

	FGuid PromptId;
	FGuid ContinueId;
	TWeakObjectPtr<UDialogueSubsystem> Subsystem;
	FTimerHandle NextLineTimer;

	void OnNextLine() const;
	void OnChoice(FGuid ChoicePromptId, FGuid TransitionId) const;
	void OnDialogueChanged(const FDialoguePrompt& Prompt);
	void AddChoiceButton(const FText& Label, const FGuid& NodePromptId, const FGuid& TransitionId);
	void UnlockNextLine() const;

	virtual void NativeOnActivated() override;
	virtual void NativeOnDeactivated() override;
	virtual bool NativeOnHandleBackAction() override;
	virtual void NativeConstruct() override;
};
