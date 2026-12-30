// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameScene/ToroLoadingWidget.h"
#include "GameFlow/GameFlowSubsystem.h"
#include "GameFlow/StateMachine/GameFlowNode.h"
#include "UserInterface/UserInterfaceConfig.h"
#include "UserInterface/ToroPlayerHUD.h"
#include "Components/WidgetSwitcher.h"
#include "Components/Image.h"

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
	if (IsValid(FlowState) && FlowState->LoadingImage.LoadSynchronous())
	{
		BackgroundImage->SetBrushFromTexture(FlowState->LoadingImage.LoadSynchronous());
		ScreenSwitcher->SetActiveWidgetIndex(0);
	}
	else
	{
		ScreenSwitcher->SetActiveWidgetIndex(1);
	}

	PeakPackages = 0;
}

void UToroLoadingWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	if (PeakPackages < 0)
	{
		TickInterval = 0.0f;
	}

	if ((TickInterval -= InDeltaTime) > 0.0f)
	{
		return;
	}
	TickInterval = 0.1f;

	if (!IsAsyncLoading())
	{
		const int32 FinishPkgs = PeakPackages > 0 ? PeakPackages : 1;
		UpdateLoadingInfo(FinishPkgs, 0, FinishPkgs);
		PeakPackages = -1;
	}

	const int32 NumPackages = GetNumAsyncPackages();
	PeakPackages = FMath::Max(PeakPackages, NumPackages);
	UpdateLoadingInfo(PeakPackages, NumPackages, PeakPackages - NumPackages);
}
