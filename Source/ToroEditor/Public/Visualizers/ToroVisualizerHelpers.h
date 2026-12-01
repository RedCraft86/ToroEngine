// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Math/Color.h"
#include "Math/Vector.h"
#include "Internationalization/Text.h"

class UFont;
class FCanvas;
class FSceneView;
class FPrimitiveDrawInterface;

namespace ToroVisualizerHelpers
{
	/**
	 * Draws the outline of a circular sector centered at Location.
	 * @param AxisX Unit vector that defines zero degrees.
	 * @param AxisY Perpendicular unit vector that defines the direction of positive angles.
	 * @param MinAngle Start angle in degrees.
	 * @param MaxAngle End angle in degrees.
	 * @param Sections Number of line segments along the arc.
	 */
	TOROEDITOR_API void DrawDiscSlice(FPrimitiveDrawInterface* PDI,
		const FVector& Location, const FVector& AxisX, const FVector& AxisY,
		float MinAngle, float MaxAngle, float Radius, uint8 Sections,
		const FLinearColor& Color, uint8 DepthPriority, float Thickness);

	/**
	 * Draws a canvas label at the projected world location when projection succeeds.
	 * @param FontScale Requested font size. Zero uses the default size of 12.
	 * @param Font Font to draw with. A null font uses the engine's small font.
	 */
	TOROEDITOR_API void DrawText(const FSceneView* View, FCanvas* Canvas, const FVector& Location,
		const FText& Text, uint8 FontScale = 12, const FLinearColor& Color = FLinearColor::White,
		bool bDrawShadow = false, const UFont* Font = nullptr);
}
