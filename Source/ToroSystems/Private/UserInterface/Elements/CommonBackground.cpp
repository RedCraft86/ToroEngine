// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserInterface/Elements/CommonBackground.h"
#include "UserInterface/Styles/ToroBorderStyles.h"
#include "Widgets/Layout/SBackgroundBlur.h"
#include "Layout/Margin.h"

UCommonBackground::UCommonBackground()
{
	Style = UToroBorderStyleHud::StaticClass();
	BackgroundBlur = 2.0f;
}

void UCommonBackground::SetBackgroundBlur(float InStrength)
{
	BackgroundBlur = InStrength;
	if (Blur.IsValid())
	{
		Blur->SetBlurStrength(BackgroundBlur);
	}
}

void UCommonBackground::SynchronizeProperties()
{
	Super::SynchronizeProperties();
	if (Blur.IsValid())
	{
		Blur->SetBlurStrength(BackgroundBlur);
	}
}

TSharedRef<SWidget> UCommonBackground::RebuildWidget()
{
	return SAssignNew(Blur, SBackgroundBlur)
		.BlurStrength(BackgroundBlur)
		.Padding(FMargin(0.0f))
		[
			Super::RebuildWidget()
		];
}

void UCommonBackground::ReleaseSlateResources(bool bReleaseChildren)
{
	Super::ReleaseSlateResources(bReleaseChildren);
	Blur.Reset();
}
