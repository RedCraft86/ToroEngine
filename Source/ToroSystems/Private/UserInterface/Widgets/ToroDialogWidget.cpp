// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserInterface/Widgets/ToroDialogWidget.h"
#include "UserInterface/Elements/CommonTextButton.h"
#include "UserInterface/Elements/ToroRichTextBlock.h"
#include "UserInterface/Styles/ToroButtonStyles.h"
#include "UserInterface/UserInterfaceConfig.h"
#include "UserInterface/ToroPlayerHUD.h"
#include "Utilities/ToroLogging.h"
#include "Components/PanelWidget.h"
#include "Components/TextBlock.h"
#include "Blueprint/WidgetTree.h"

UToroDialogWidget::UToroDialogWidget()
	: ChoiceButtonStyle(UToroButtonStyleDefault::StaticClass())
	, ChoiceButtonPadding(10.0f)
{
	SetVisibilityInternal(ESlateVisibility::Visible);
}

bool UToroDialogWidget::Create(
	const UObject* ContextObject,
	const FText& TitleText,
	const FText& BodyText,
	const TArray<FText>& Choices,
	bool bShouldPauseGame,
	FToroDialogReturnDelegate OnClosed,
	int32 AutoSelectIdx,
	float AutoSelectTime)
{
	if (!OnClosed.IsBound())
	{
		TORO_LOG(Warning, TEXT("Modal Dialog has no influence. Make sure to bind OnClosed."));
		return false;
	}

	if (UToroDialogWidget* NewDialog = CreateInternal(
		ContextObject,
		TitleText,
		BodyText,
		Choices,
		bShouldPauseGame,
		AutoSelectIdx,
		AutoSelectTime))
	{
		NewDialog->BPDelegate = OnClosed;
		return true;
	}

	return false;
}

FToroDialogReturnDelegateNative::RegistrationType* UToroDialogWidget::Create(
	const UObject* ContextObject,
	const FText& TitleText,
	const FText& BodyText,
	const TArray<FText>& Choices,
	bool bShouldPauseGame,
	int32 AutoSelectIdx,
	float AutoSelectTime)
{
	if (UToroDialogWidget* NewDialog = CreateInternal(
		ContextObject,
		TitleText,
		BodyText,
		Choices,
		bShouldPauseGame,
		AutoSelectIdx,
		AutoSelectTime))
	{
		return &NewDialog->NativeDelegate;
	}

	return nullptr;
}

UToroDialogWidget* UToroDialogWidget::CreateInternal(
	const UObject* ContextObject,
	const FText& TitleText,
	const FText& BodyText,
	const TArray<FText>& Choices,
	bool bShouldPauseGame,
	int32 AutoSelectIdx,
	float AutoSelectTime)
{
	AToroPlayerHUD* HUD = AToroPlayerHUD::Get(ContextObject);
	if (!IsValid(HUD) || !HUD->HasMasterWidget())
	{
		TORO_LOG(Error, TEXT("HUD or MasterWidget is unavailable."));
		return nullptr;
	}

	UClass* WidgetClass = UUserInterfaceConfig::Get().GetMenuClass(UToroDialogWidget::StaticClass());
	if (!IsValid(WidgetClass) || WidgetClass->HasAnyClassFlags(CLASS_Abstract))
	{
		TORO_LOG(Error, TEXT("Class in project settings was not provided or invalid."));
		return nullptr;
	}

	UToroDialogWidget* Dialog = CreateWidget<UToroDialogWidget>(HUD->GetOwningPlayerController(), WidgetClass);
	if (!IsValid(Dialog))
	{
		TORO_LOG(Error, TEXT("Modal Dialog could not be created."));
		return nullptr;
	}

	Dialog->bPausesGame = bShouldPauseGame;
	Dialog->InitializeDialog(TitleText, BodyText, Choices);
	if (AutoSelectIdx >= 0 && AutoSelectTime >= 3.0f
		&& Dialog->Buttons.IsValidIndex(AutoSelectIdx)
		&& IsValid(Dialog->Buttons[AutoSelectIdx]))
	{
		Dialog->SetupAutoSelection(AutoSelectIdx, AutoSelectTime, Choices);
	}

	const EToroWidgetInstAddResult PushResult = HUD->AddWidgetInstance(Dialog, EToroWidgetLayer::Modal);
	if (PushResult != EToroWidgetInstAddResult::Success)
	{
		TORO_LOG(Error, TEXT("Modal Dialog could not be pushed because: %s"),
			*ToroEngine::Logging::EnumToString<EToroWidgetInstAddResult>(PushResult));
		return nullptr;
	}

	return Dialog;
}

void UToroDialogWidget::InitializeDialog(const FText& TitleText, const FText& BodyText, const TArray<FText>& Choices)
{
	ButtonContainer->ClearChildren();
	TitleBlock->SetText(TitleText);
	BodyBlock->SetText(BodyText);

	// The buttons array will still map to the correct indices even if entries are skipped.
	Buttons.SetNum(Choices.Num());
	for (int32 i = 0; i < Choices.Num(); i++)
	{
		if (Choices[i].IsEmptyOrWhitespace())
		{
			Buttons[i] = nullptr;
			continue;
		}

		if (UCommonTextButton* NewButton = WidgetTree->ConstructWidget<UCommonTextButton>())
		{
			if (!ButtonContainer->AddChild(NewButton))
			{
				Buttons[i] = nullptr;
				TORO_LOG(Warning,
					TEXT("Failed to attach dialog button for choice %d ('%s')"),
					i, *Choices[i].ToString());
				continue;
			}

			NewButton->SetButtonText(Choices[i]);
			NewButton->SetStyle(ChoiceButtonStyle);
			NewButton->SetPadding(ChoiceButtonPadding);
			NewButton->OnClicked().AddUObject(this, &UToroDialogWidget::OnOptionClicked, i);
			Buttons[i] = NewButton;
		}
		else
		{
			Buttons[i] = nullptr;
			TORO_LOG(Warning, TEXT("Failed to create dialog button for choice '%s'"), *Choices[i].ToString());
		}
	}
}

void UToroDialogWidget::SetupAutoSelection(int32 Index, float Time, const TArray<FText>& Choices)
{
	AutoSelectIndex = Index;
	AutoSelectTimer = FMath::Max(Time, 3.0f);
	AutoSelectChoice = Choices[Index];
}

void UToroDialogWidget::OnOptionClicked(int32 Index)
{
	if (IsActivated())
	{
		SelectedIndex = Index;

		DeactivateWidget();
		NativeDelegate.ExecuteIfBound(SelectedIndex);
		BPDelegate.ExecuteIfBound(SelectedIndex);
	}
}

bool UToroDialogWidget::NativeOnHandleBackAction()
{
	if (!bIsBackHandler || !IsActivated())
	{
		return false;
	}

	OnOptionClicked(INDEX_NONE);
	return true;
}

void UToroDialogWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	if (!IsActivated() || AutoSelectIndex < 0 || AutoSelectTimer == 0.0f)
	{
		return;
	}

	if ((AutoSelectTimer -= InDeltaTime) <= 0.0f)
	{
		OnOptionClicked(AutoSelectIndex);
	}
	else if (UCommonTextButton* AutoSelectButton = Buttons[AutoSelectIndex])
	{
		AutoSelectButton->SetButtonText(FText::Format(
			INVTEXT("{0} ({1}s)"),
			AutoSelectChoice,
			FText::AsNumber(FMath::CeilToInt(AutoSelectTimer))
		));
	}
}
