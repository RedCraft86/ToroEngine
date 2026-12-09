// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "CommonBorder.h"
#include "CommonBackground.generated.h"

class SBackgroundBlur;

/**
 * A Common UI border that blurs the scene and widgets behind it.
 * Use a translucent border style to show the blur while keeping the border's
 * content sharp. Defaults to the Toro translucent HUD style.
 */
UCLASS(MinimalAPI, NotBlueprintable, BlueprintType, PrioritizeCategories = (CommonBorder, Appearance))
class UCommonBackground final : public UCommonBorder
{
	GENERATED_BODY()
	
public:

	TOROSYSTEMS_API UCommonBackground();

	/** Returns the configured strength of the blur behind this border. */
	UFUNCTION(BlueprintPure, Category = Appearance)
	float GetBackgroundBlur() const { return BackgroundBlur; }

	/** Sets the blur strength and updates the displayed background immediately. Zero disables the blur. */
	UFUNCTION(BlueprintCallable, Category = Appearance)
	TOROSYSTEMS_API void SetBackgroundBlur(float InStrength);

private:

	/** Strength of the blur behind the border. Zero disables the blur. */
	UPROPERTY(EditAnywhere, Category = Appearance)
	float BackgroundBlur = 2.0f;

	TSharedPtr<SBackgroundBlur> Blur;

	virtual void SynchronizeProperties() override;
	virtual TSharedRef<SWidget> RebuildWidget() override;
	virtual void ReleaseSlateResources(bool bReleaseChildren) override;
};
