// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Kismet/BlueprintFunctionLibrary.h"
#include "ToroWidgetLibrary.generated.h"

class UUserWidget;
class UWidgetAnimation;

/**
 * Utility functions for working with UMG user widgets in C++ and Blueprints.
 */
UCLASS(MinimalAPI, NotBlueprintable, NotBlueprintType)
class UToroWidgetLibrary final : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	/**
	 * Prepares one animation on the target widget without starting playback.
	 * Invalid targets and animations without a valid movie scene are skipped.
	 */
	UFUNCTION(BlueprintCallable, Category = Widget, meta = (DefaultToSelf = Target))
	static TOROCORE_API void InitWidgetAnimation(UUserWidget* Target, UWidgetAnimation* Animation);

	/**
	 * Prepares all animations declared by the widget Blueprint, including those inherited from parent Blueprints.
	 * Invalid targets and animations without a valid movie scene are skipped.
	 */
	UFUNCTION(BlueprintCallable, Category = Widget, meta = (DefaultToSelf = Target))
	static TOROCORE_API void InitWidgetAnimations(UUserWidget* Target);
};
