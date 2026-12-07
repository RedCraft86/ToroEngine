// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserInterface/Master/ToroMasterWidget.h"
#include "UserInterface/Master/ToroMasterWidgetStack.h"
#include "UserInterface/Master/ToroMasterWidgetOverlay.h"
#include "UserInterface/Bases/ToroUserWidget.h"
#include "Camera/PlayerCameraManager.h"
#include "Blueprint/WidgetTree.h"
#include "Components/OverlaySlot.h"
#include "Components/Overlay.h"

void UToroMasterWidget::RemoveWidget(UToroUserWidget* Instance) const
{
	GameplayLayer->RemoveWidget(Instance);
	MenuLayer->RemoveWidget(Instance);
	ModalLayer->RemoveWidget(Instance);
	OverlayLayer->RemoveWidget(Instance);
}

UToroUserWidget* UToroMasterWidget::AddWidget(const TSubclassOf<UToroUserWidget>& Class, EToroWidgetLayer Layer) const
{
	if (!IsValid(Class) || Class->HasAnyClassFlags(CLASS_Abstract))
	{
		return nullptr;
	}

	switch (Layer)
	{
	case EToroWidgetLayer::Gameplay:
		return GameplayLayer->AddWidget(Class);

	case EToroWidgetLayer::Menu:
		return MenuLayer->AddWidget(Class);

	case EToroWidgetLayer::Modal:
		return ModalLayer->AddWidget(Class);

	case EToroWidgetLayer::Overlay:
		return OverlayLayer->AddWidget(Class);
	}

	return nullptr;
}

EToroWidgetInstAddResult UToroMasterWidget::AddWidget(UToroUserWidget* Instance, EToroWidgetLayer Layer) const
{
	if (!IsValid(Instance))
	{
		return EToroWidgetInstAddResult::Invalid;
	}

	switch (Layer)
	{
	case EToroWidgetLayer::Gameplay:
		return GameplayLayer->AddWidget(Instance);

	case EToroWidgetLayer::Menu:
		return MenuLayer->AddWidget(Instance);

	case EToroWidgetLayer::Modal:
		return ModalLayer->AddWidget(Instance);

	case EToroWidgetLayer::Overlay:
		return OverlayLayer->AddWidget(Instance);
	}

	return EToroWidgetInstAddResult::Unknown;
}

// ReSharper disable once CppParameterMayBeConstPtrOrRef
void UToroMasterWidget::OnMenuChanged(UCommonActivatableWidget* Widget) const
{
	if (Widget)
	{
		GameplayLayer->DeactivateWidget();
	}
	else
	{
		GameplayLayer->ActivateWidget();
	}
}

bool UToroMasterWidget::Initialize()
{
	const bool bInitializedThisFrame = Super::Initialize();
	if (bInitializedThisFrame && WidgetTree)
	{
		UOverlay* RootOverlay = WidgetTree->ConstructWidget<UOverlay>(UOverlay::StaticClass(), TEXT("RootOverlay"));
		RootOverlay->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
		WidgetTree->RootWidget = RootOverlay;

		auto AttachWidget = [](UOverlay* Parent, UWidget* Attachment)
		{
			UOverlaySlot* OverlaySlot = Parent->AddChildToOverlay(Attachment);
			OverlaySlot->SetHorizontalAlignment(HAlign_Fill);
			OverlaySlot->SetVerticalAlignment(VAlign_Fill);
			OverlaySlot->SetPadding(FMargin(0.0f));
		};

		FadeOverlay = WidgetTree->ConstructWidget<UOverlay>(UOverlay::StaticClass(), TEXT("FadeOverlay"));
		FadeOverlay->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
		AttachWidget(RootOverlay, FadeOverlay);

		GameplayLayer = WidgetTree->ConstructWidget<UToroMasterWidgetOverlay>(
			UToroMasterWidgetOverlay::StaticClass(), TEXT("GameplayLayer"));
		GameplayLayer->ConfigureAsGameplayRoot();
		AttachWidget(FadeOverlay, GameplayLayer);

		MenuLayer = WidgetTree->ConstructWidget<UToroMasterWidgetStack>(
			UToroMasterWidgetStack::StaticClass(), TEXT("MenuLayer"));
		MenuLayer->OnDisplayedWidgetChanged().AddUObject(this, &UToroMasterWidget::OnMenuChanged);
		AttachWidget(FadeOverlay, MenuLayer);

		ModalLayer = WidgetTree->ConstructWidget<UToroMasterWidgetStack>(
			UToroMasterWidgetStack::StaticClass(), TEXT("ModalLayer"));
		AttachWidget(RootOverlay, ModalLayer);

		OverlayLayer = WidgetTree->ConstructWidget<UToroMasterWidgetOverlay>(
			UToroMasterWidgetOverlay::StaticClass(), TEXT("OverlayLayer"));
		AttachWidget(RootOverlay, OverlayLayer);
	}

	return bInitializedThisFrame;
}

void UToroMasterWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	const APlayerCameraManager* PCM = GetOwningPlayerCameraManager();
	const bool bHasCameraFade = IsValid(PCM) && PCM->bEnableFading && PCM->FadeAmount > 0.0f;

	FadeOverlay->SetRenderOpacity(bHasCameraFade
		? 1.0f - PCM->FadeAmount
		: 1.0f);

	FadeOverlay->SetVisibility(bHasCameraFade
		? ESlateVisibility::HitTestInvisible
		: ESlateVisibility::SelfHitTestInvisible);
}
