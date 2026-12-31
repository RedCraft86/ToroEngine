// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserInterface/Bases/ToroMenuWidget.h"
#include "GamePlayer/ToroPlayerController.h"
#include "GameWorld/ToroWorldSettings.h"

UToroMenuWidget::UToroMenuWidget()
	: InputConfig(ECommonInputMode::Menu, EMouseCaptureMode::NoCapture, EMouseLockMode::LockAlways)
{
	bEnableFading = false;
	bAutoActivate = false;
	bSetVisibilityOnActivated = false;
	bSetVisibilityOnDeactivated = false;
	bSupportsActivationFocus = true;
	bAutoRestoreFocus = true;
	bIsBackHandler = true;
	bIsModal = true;
}

void UToroMenuWidget::NativeOnActivated()
{
	Super::NativeOnActivated();
	UpdateDiegeticDip();
	UpdatePauseRequest();
}

void UToroMenuWidget::NativeOnDeactivated()
{
	Super::NativeOnDeactivated();
	UpdateDiegeticDip();
	UpdatePauseRequest();
}

TOptional<FUIInputConfig> UToroMenuWidget::GetDesiredInputConfig() const
{
	const TOptional<FUIInputConfig> BPConfig = Super::GetDesiredInputConfig();
	return BPConfig.IsSet() ? BPConfig : InputConfig;
}

void UToroMenuWidget::UpdateDiegeticDip() const
{
	if (const AToroWorldSettings* WS = AToroWorldSettings::Get(this))
	{
		if (!IsActivated())
		{
			WS->ClearAudioDip(this, EWorldAudioType::Diegetic);
			return;
		}

		if (bDipDiegeticAudio)
		{
			WS->RequestAudioDip(this, EWorldAudioType::Diegetic, 0.5f);
		}
		else
		{
			WS->ClearAudioDip(this, EWorldAudioType::Diegetic);
		}
	}
}

void UToroMenuWidget::UpdatePauseRequest() const
{
	if (AToroPlayerController* PC = GetOwningPlayer<AToroPlayerController>())
	{
		if (!IsActivated())
		{
			PC->ReleasePause(this);
			return;
		}

		if (bPausesGame)
		{
			PC->RequestPause(this);
		}
		else
		{
			PC->ReleasePause(this);
		}
	}
}
