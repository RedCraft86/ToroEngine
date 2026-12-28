// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Tutorials/ToroTutorialWidget.h"
#include "Tutorials/TutorialDatabase.h"
#include "Tutorials/TutorialSubsystem.h"
#include "UserInterface/Elements/CommonTextButton.h"
#include "UserInterface/Styles/ToroButtonStyles.h"
#include "UserInterface/UserInterfaceConfig.h"
#include "UserInterface/ToroPlayerHUD.h"
#include "Components/RichTextBlock.h"
#include "Components/ScrollBox.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Blueprint/WidgetTree.h"
#include "Engine/GameInstance.h"
#include "Engine/Texture2D.h"

UToroTutorialWidget::UToroTutorialWidget()
	: EntryButtonPadding(0.0f, 2.0f)
{
	bPausesGame = true;
	EntryButtonStyle = UToroButtonStyleDefault::StaticClass();
}

UToroTutorialWidget* UToroTutorialWidget::Push(const UObject* ContextObject)
{
	AToroPlayerHUD* HUD = AToroPlayerHUD::Get(ContextObject);
	if (!IsValid(HUD))
	{
		return nullptr;
	}

	UClass* MenuClass = UUserInterfaceConfig::Get().MenuWidgets.Get(StaticClass());
	return Cast<UToroTutorialWidget>(HUD->AddWidget(MenuClass, EToroWidgetLayer::Menu));
}

void UToroTutorialWidget::OnCloseClicked()
{
	DeactivateWidget();
}

void UToroTutorialWidget::OnOptionClicked(UCommonTextButton* Option)
{
	if (Option && SelectedButton == Option)
	{
		return;
	}

	SelectedButton = Option;
	FGameplayTag SelectedTag = FGameplayTag::EmptyTag;
	for (const TPair<FGameplayTag, TWeakObjectPtr<UCommonTextButton>>& Page : EntryButtons)
	{
		if (Page.Value.IsValid())
		{
			if (Page.Value == Option)
			{
				Page.Value->SetIsSelected(true, false);
				SelectedTag = Page.Key;
			}
			else
			{
				Page.Value->ClearSelection();
			}
		}
	}

	if (const FTutorialEntry* Entry = FTutorialEntry::Get(this, SelectedTag))
	{
		TitleText->SetText(Entry->DisplayName);
		BodyText->SetText(Entry->Description);
		BodyText->SetVisibility(ESlateVisibility::HitTestInvisible);

		if (Entry->Image.IsNull())
		{
			DisplayImage->SetBrushFromTexture(nullptr);
			ImageWrapper->SetVisibility(ESlateVisibility::Collapsed);
		}
		else
		{
			DisplayImage->SetBrushFromTexture(Entry->Image.LoadSynchronous());
			ImageWrapper->SetVisibility(ESlateVisibility::HitTestInvisible);
		}
	}
	else
	{
		TitleText->SetText(INVTEXT("None Selected"));
		BodyText->SetVisibility(ESlateVisibility::Collapsed);

		DisplayImage->SetBrushFromTexture(nullptr);
		ImageWrapper->SetVisibility(ESlateVisibility::Collapsed);
	}

	PlayAnimation(UpdateAnim);
}

void UToroTutorialWidget::NativeConstruct()
{
	Super::NativeConstruct();
	CloseButton->OnClicked().RemoveAll(this);
	CloseButton->OnClicked().AddUObject(this, &UToroTutorialWidget::OnCloseClicked);
}

void UToroTutorialWidget::NativeOnActivated()
{
	Super::NativeOnActivated();
	EntryContainer->ClearChildren();
	EntryButtons.Reset();

	const UGameInstance* GameInstance = GetGameInstance();
	UTutorialSubsystem* Subsystem = IsValid(GameInstance) ? GameInstance->GetSubsystem<UTutorialSubsystem>() : nullptr;
	if (!IsValid(Subsystem))
	{
		OnOptionClicked(nullptr);
		return;
	}

	UCommonTextButton* FirstButton = nullptr;
	const TArray<FGameplayTag> Tutorials = Subsystem->GetUnlockedTutorials();
	EntryButtons.Reserve(Tutorials.Num());
	for (const FGameplayTag& TutorialTag : Tutorials)
	{
		if (const FTutorialEntry* Entry = FTutorialEntry::Get(this, TutorialTag))
		{
			UCommonTextButton* Button = WidgetTree->ConstructWidget<UCommonTextButton>();
			Button->SetStyle(EntryButtonStyle);
			Button->SetPadding(EntryButtonPadding);
			Button->SetButtonText(Entry->DisplayName);
			Button->SetIsSelectable(true);
			Button->SetIsInteractableWhenSelected(false);
			Button->OnClicked().AddUObject(this, &UToroTutorialWidget::OnOptionClicked, Button);
			EntryButtons.Add(TutorialTag, Button);
			EntryContainer->AddChild(Button);
			if (!FirstButton)
			{
				FirstButton = Button;
			}
		}
	}

	const FGameplayTag Focused = Subsystem->GetFocusedTutorial();
	if (UCommonTextButton* Button = EntryButtons.FindRef(Focused).Get())
	{
		OnOptionClicked(Button);
		EntryContainer->ScrollWidgetIntoView(Button);
	}
	else
	{
		OnOptionClicked(FirstButton);
	}
}
