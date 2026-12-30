// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameFlow/ToroLoadingWidget.h"
#include "GameFlow/GameFlowSubsystem.h"
#include "GameFlow/StateMachine/GameFlowNode.h"
#include "UserInterface/UserInterfaceConfig.h"
#include "UserInterface/ToroPlayerHUD.h"
#include "Components/WidgetSwitcher.h"
#include "Components/Image.h"
#include "UObject/UObjectGlobals.h"

UToroLoadingWidget::UToroLoadingWidget()
{
	bPausesGame = false;
}

UToroLoadingWidget* UToroLoadingWidget::Push(const UObject* ContextObject)
{
	AToroPlayerHUD* HUD = AToroPlayerHUD::Get(ContextObject);
	if (!IsValid(HUD))
	{
		return nullptr;
	}

	UClass* MenuClass = UUserInterfaceConfig::Get().MenuWidgets.Get(StaticClass());
	return Cast<UToroLoadingWidget>(HUD->AddWidget(MenuClass, EToroWidgetLayer::Menu));
}

void UToroLoadingWidget::NativeOnActivated()
{
	Super::NativeOnActivated();
	const UGameFlowSubsystem* FlowSystem = UGameFlowSubsystem::Get(this);
	const UGameFlowNode* FlowState = IsValid(FlowSystem) ? FlowSystem->GetActiveState() : nullptr;
	UTexture2D* LoadingImage = IsValid(FlowState) ? FlowState->LoadingImage.LoadSynchronous() : nullptr;
	if (LoadingImage)
	{
		BackgroundImage->SetBrushFromTexture(LoadingImage);
		ScreenSwitcher->SetActiveWidgetIndex(0);
	}
	else
	{
		ScreenSwitcher->SetActiveWidgetIndex(1);
	}

	PeakPackages = 0;
	TickInterval = 0.0f;
}

void UToroLoadingWidget::NativeOnDeactivated()
{
	Super::NativeOnDeactivated();
	const int32 PackagesCount = PeakPackages > 0 ? PeakPackages : 1;
	UpdateLoadingInfo(PackagesCount, 0, PackagesCount);
}

void UToroLoadingWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	if (!IsActivated() || (TickInterval -= InDeltaTime) > 0.0f)
	{
		return;
	}
	TickInterval = 0.1f;

	const int32 NumPackages = GetNumAsyncPackages();
	PeakPackages = FMath::Max(PeakPackages, NumPackages);
	UpdateLoadingInfo(PeakPackages, NumPackages, PeakPackages - NumPackages);
}
