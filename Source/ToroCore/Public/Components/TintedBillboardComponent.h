// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Components/BillboardComponent.h"
#include "TintedBillboardComponent.generated.h"

/**
 * Billboard component with a configurable tint for its camera-facing sprite.
 */
UCLASS(MinimalAPI, ClassGroup = (Rendering), meta = (BlueprintSpawnableComponent, ChildCanTick = true))
class UTintedBillboardComponent : public UBillboardComponent
{
	GENERATED_BODY()

public:

	TOROCORE_API UTintedBillboardComponent();

	/** Sets the sprite tint and refreshes rendering when the color changes. */
	UFUNCTION(BlueprintCallable, Category = "Rendering|Components|Sprite")
	TOROCORE_API virtual void SetSpriteColor(const FLinearColor InNewColor);

	/** Returns the configured sprite tint. */
	UFUNCTION(BlueprintPure, Category = "Rendering|Components|Sprite")
	[[nodiscard]] const FLinearColor& GetSpriteColor() const
	{
		return SpriteColor;
	}

protected:

	/** Tint multiplied into the billboard's draw color. White leaves the draw color unchanged. */
	UPROPERTY(EditAnywhere, Category = Sprite)
	FLinearColor SpriteColor;

	TOROCORE_API virtual FPrimitiveSceneProxy* CreateSceneProxy() override;
};
