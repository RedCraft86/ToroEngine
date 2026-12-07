// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserInterface/Master/ToroMasterWidgetOverlay.h"
#include "Blueprint/WidgetTree.h"
#include "Components/OverlaySlot.h"
#include "Components/Overlay.h"

UToroMasterWidgetOverlay::UToroMasterWidgetOverlay()
	: WidgetPool(*this)
{
	bEnableFading = false;
	bAutoActivate = false;
	bSupportsActivationFocus = false;
}

void UToroMasterWidgetOverlay::ConfigureAsGameplayRoot()
{
	bGameplayRoot = true;
	bEnableFading = true;
	bAutoActivate = true;
	bSupportsActivationFocus = true;
}

void UToroMasterWidgetOverlay::RemoveWidget(UToroUserWidget* Instance)
{
	if (IsValid(Instance) && RootOverlay->GetAllChildren().Contains(Instance))
	{
		Instance->DeactivateWidget();
		Instance->RemoveFromParent();
		WidgetPool.Release(Instance);
	}
}

UToroUserWidget* UToroMasterWidgetOverlay::AddWidget(const TSubclassOf<UToroUserWidget>& Class)
{
	if (!IsValid(Class) || Class->HasAnyClassFlags(CLASS_Abstract))
	{
		return nullptr;
	}

	TArray<UWidget*> AttachedWidgets = RootOverlay->GetAllChildren();
	for (UWidget* AttachedWidget : AttachedWidgets)
	{
		if (IsValid(AttachedWidget) && AttachedWidget->GetClass() == Class)
		{
			return Cast<UToroUserWidget>(AttachedWidget);
		}
	}

	if (UToroUserWidget* NewWidget = WidgetPool.GetOrCreateInstance<UToroUserWidget>(Class))
	{
		UOverlaySlot* OverlaySlot = RootOverlay->AddChildToOverlay(NewWidget);
		OverlaySlot->SetHorizontalAlignment(HAlign_Fill);
		OverlaySlot->SetVerticalAlignment(VAlign_Fill);
		OverlaySlot->SetPadding(FMargin(0.0f));
		NewWidget->ActivateWidget();
		return NewWidget;
	}

	return nullptr;
}

// ReSharper disable once CppMemberFunctionMayBeConst
EToroWidgetInstAddResult UToroMasterWidgetOverlay::AddWidget(UToroUserWidget* Instance)
{
	if (!IsValid(Instance))
	{
		return EToroWidgetInstAddResult::Invalid;
	}

	const UClass* WidgetClass = Instance->GetClass();
	TArray<UWidget*> AttachedWidgets = RootOverlay->GetAllChildren();
	for (const UWidget* AttachedWidget : AttachedWidgets)
	{
		if (IsValid(AttachedWidget) && AttachedWidget->GetClass() == WidgetClass)
		{
			return EToroWidgetInstAddResult::Duplicate;
		}
	}

	UOverlaySlot* OverlaySlot = RootOverlay->AddChildToOverlay(Instance);
	OverlaySlot->SetHorizontalAlignment(HAlign_Fill);
	OverlaySlot->SetVerticalAlignment(VAlign_Fill);
	OverlaySlot->SetPadding(FMargin(0.0f));
	Instance->ActivateWidget();

	return EToroWidgetInstAddResult::Success;
}

bool UToroMasterWidgetOverlay::Initialize()
{
	const bool bInitializedThisFrame = Super::Initialize();
	if (bInitializedThisFrame && WidgetTree)
	{
		RootOverlay = WidgetTree->ConstructWidget<UOverlay>(UOverlay::StaticClass(), TEXT("RootOverlay"));
		WidgetTree->RootWidget = RootOverlay;
	}

	return bInitializedThisFrame;
}

void UToroMasterWidgetOverlay::ReleaseSlateResources(bool bReleaseChildren)
{
	Super::ReleaseSlateResources(bReleaseChildren);
	WidgetPool.ReleaseAllSlateResources();
}

TOptional<FUIInputConfig> UToroMasterWidgetOverlay::GetDesiredInputConfig() const
{
	if (!bGameplayRoot)
	{
		return Super::GetDesiredInputConfig();
	}

	return FUIInputConfig(
		ECommonInputMode::Game,
		EMouseCaptureMode::CapturePermanently_IncludingInitialMouseDown,
		EMouseLockMode::LockOnCapture,
		true
	);
}
