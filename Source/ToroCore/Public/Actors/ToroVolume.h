// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "GameFramework/Volume.h"
#include "ToroVolume.generated.h"

/**
 * Base brush volume with optional editor viewport ticking and a custom brush color.
 * Actor ticking is disabled by default.
 */
UCLASS(Blueprintable, BlueprintType, meta = (ChildCanTick = true))
class TOROCORE_API AToroVolume : public AVolume
{
	GENERATED_BODY()

public:

	AToroVolume();

protected:
#if WITH_EDITORONLY_DATA
	/** Allows the volume to tick in editor viewports when actor ticking is enabled. */
	UPROPERTY(EditDefaultsOnly, Category = Tick)
	bool bTickInEditor = false;

	/** Enables the custom editor brush color. */
	UPROPERTY(EditAnywhere, Category = BrushSettings, meta = (InlineEditConditionToggle))
	bool bColoredVolume = false;

	/** Color used to draw the volume brush in editor viewports when custom coloring is enabled. */
	UPROPERTY(EditAnywhere, Category = BrushSettings, DisplayName = "Color",
		meta = (HideAlphaChannel, EditCondition = bColoredVolume))
	FColor VolumeColor = FColor::Green;
#endif

	virtual void Tick(float DeltaSeconds) override;
#if WITH_EDITOR
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual bool ShouldTickIfViewportsOnly() const override
	{
		return bTickInEditor;
	}
#endif
};
