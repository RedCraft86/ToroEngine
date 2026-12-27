// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Dialogue/ToroDialogueWidget.h"
#include "Dialogue/DialogueSubsystem.h"
#include "UserInterface/Styles/ToroButtonStyles.h"
#include "UserInterface/Elements/ToroRichTextBlock.h"
#include "UserInterface/Elements/CommonTextButton.h"
#include "UserInterface/UserInterfaceConfig.h"
#include "UserInterface/ToroPlayerHUD.h"
#include "Blueprint/WidgetTree.h"
#include "CommonButtonBase.h"
#include "Components/PanelWidget.h"
#include "Components/TextBlock.h"
#include "Engine/World.h"
#include "TimerManager.h"

UToroDialogueWidget::UToroDialogueWidget()
{
	bPausesGame = false;
	ChoiceButtonStyle = UToroButtonStyleDefault::StaticClass();
}

UToroDialogueWidget* UToroDialogueWidget::Push(const UObject* ContextObject)
{
	AToroPlayerHUD* HUD = AToroPlayerHUD::Get(ContextObject);
	if (!IsValid(HUD))
	{
		return nullptr;
	}

	const TSubclassOf<UUserWidget> WidgetClass = UUserInterfaceConfig::Get().MenuWidgets.Get(StaticClass());
	return Cast<UToroDialogueWidget>(HUD->AddWidget(WidgetClass.Get(), EToroWidgetLayer::Menu));
}

void UToroDialogueWidget::OnSkipClicked() const
{
	if (LineText->IsPrinting())
	{
		LineText->SkipPrinting();
		return;
	}

	if (Subsystem.IsValid() && PromptId.IsValid() && SkipButton->IsInteractionEnabled())
	{
		SkipButton->SetIsInteractionEnabled(false);
		Subsystem->SubmitInput(PromptId, ContinueId);
	}
}

void UToroDialogueWidget::OnChoice(FGuid ChoicePromptId, FGuid TransitionId) const
{
	if (Subsystem.IsValid() && ChoicePromptId == PromptId)
	{
		Subsystem->SubmitInput(ChoicePromptId, TransitionId);
	}
}

void UToroDialogueWidget::OnDialogueChanged(const FDialoguePrompt& Prompt)
{
	PromptId = Prompt.Id;
	ContinueId = Prompt.ContinueId;
	SkipButton->SetIsInteractionEnabled(false);
	SkipButton->SetVisibility(ESlateVisibility::Hidden);
	ChoiceContainer->ClearChildren();

	FTimerManager& Timers = GetWorld()->GetTimerManager();
	Timers.ClearTimer(NextLineTimer);
	SpeakerName->SetText(Prompt.Speaker);
	LineText->PrintText(Prompt.Line);

	for (const FDialoguePromptChoice& Choice : Prompt.Choices)
	{
		AddChoiceButton(Choice.Label, Prompt.Id, Choice.TransitionId);
	}

	if (Prompt.Choices.IsEmpty())
	{
		if (SkipDelay > 0.0f)
		{
			Timers.SetTimer(NextLineTimer, this, &UToroDialogueWidget::UnlockNextLine, SkipDelay, false);
		}
		else
		{
			UnlockNextLine();
		}
	}

	PlayAnimation(DialogueAnimation);
}

void UToroDialogueWidget::AddChoiceButton(const FText& Label, const FGuid& NodePromptId, const FGuid& TransitionId)
{
	UCommonTextButton* Button = WidgetTree->ConstructWidget<UCommonTextButton>();
	Button->SetStyle(ChoiceButtonStyle);
	Button->SetPadding(ChoiceButtonPadding);
	Button->SetButtonText(Label);
	Button->OnClicked().AddUObject(this, &UToroDialogueWidget::OnChoice, NodePromptId, TransitionId);
	if (Subsystem->IsChoiceTaken(TransitionId))
	{
		Button->SetColorAndOpacity(FLinearColor(0.5f, 0.5f, 0.5f, 1.0f));
	}

	ChoiceContainer->AddChild(Button);
}

void UToroDialogueWidget::UnlockNextLine() const
{
	SkipButton->SetIsInteractionEnabled(true);
	SkipButton->SetVisibility(ESlateVisibility::Visible);
}

void UToroDialogueWidget::NativeOnActivated()
{
	Super::NativeOnActivated();
	Subsystem = GetWorld()->GetSubsystem<UDialogueSubsystem>();
	if (UDialogueSubsystem* Dialogue = Subsystem.Get())
	{
		Dialogue->OnPromptChanged().AddUObject(this, &UToroDialogueWidget::OnDialogueChanged);
		Dialogue->OnClosed().AddUObject(this, &UToroDialogueWidget::DeactivateWidget);
		const FDialoguePrompt& Prompt = Dialogue->GetCurrentPrompt();
		if (Prompt.Id.IsValid())
		{
			OnDialogueChanged(Prompt);
		}
	}
}

void UToroDialogueWidget::NativeOnDeactivated()
{
	if (const UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(NextLineTimer);
	}

	if (UDialogueSubsystem* Dialogue = Subsystem.Get())
	{
		Dialogue->OnPromptChanged().RemoveAll(this);
		Dialogue->OnClosed().RemoveAll(this);
	}

	Subsystem.Reset();
	PromptId.Invalidate();
	ContinueId.Invalidate();
	SkipButton->SetIsInteractionEnabled(false);
	SkipButton->SetVisibility(ESlateVisibility::Hidden);
	ChoiceContainer->ClearChildren();
	Super::NativeOnDeactivated();
}

bool UToroDialogueWidget::NativeOnHandleBackAction()
{
	return true;
}

void UToroDialogueWidget::NativeConstruct()
{
	Super::NativeConstruct();
	SkipButton->OnClicked().RemoveAll(this);
	SkipButton->OnClicked().AddUObject(this, &UToroDialogueWidget::OnSkipClicked);
	SkipButton->SetVisibility(ESlateVisibility::Hidden);
	SkipButton->SetIsInteractionEnabled(false);
}
