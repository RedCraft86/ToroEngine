// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Libraries/ToroWidgetLibrary.h"
#include "Blueprint/WidgetBlueprintGeneratedClass.h"
#include "Blueprint/UserWidget.h"
#include "Animation/WidgetAnimation.h"
#include "Utilities/RobAccess.h"
#include "MovieScene.h"

ROB_DEFINE_FUNC(
	UUserWidget,
	GetOrAddAnimationState,
	TSharedPtr<FWidgetAnimationState>,
	UWidgetAnimation*
);

void UToroWidgetLibrary::InitWidgetAnimation(UUserWidget* Target, UWidgetAnimation* Animation)
{
	if (IsValid(Target) && IsValid(Animation) && IsValid(Animation->GetMovieScene()))
	{
		(Target->*RobAccess(UUserWidget, GetOrAddAnimationState))(Animation);
	}
}

void UToroWidgetLibrary::InitWidgetAnimations(UUserWidget* Target)
{
	if (!IsValid(Target))
	{
		return;
	}

	for (UClass* Class = Target->GetClass(); Class; Class = Class->GetSuperClass())
	{
		if (const UWidgetBlueprintGeneratedClass* BPClass = Cast<UWidgetBlueprintGeneratedClass>(Class))
		{
			for (UWidgetAnimation* Animation : BPClass->Animations)
			{
				if (IsValid(Animation) && IsValid(Animation->GetMovieScene()))
				{
					(Target->*RobAccess(UUserWidget, GetOrAddAnimationState))(Animation);
				}
			}
		}
	}
}