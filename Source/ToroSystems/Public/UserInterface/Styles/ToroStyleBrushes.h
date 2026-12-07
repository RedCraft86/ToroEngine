// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Math/Color.h"
#include "Math/Vector2D.h"
#include "Styling/SlateBrush.h"

namespace ToroEngine::UI
{
	inline FSlateBrush MakeBoxBrush(const FLinearColor& Fill)
	{
		FSlateBrush Brush;
		Brush.DrawAs = ESlateBrushDrawType::Box;
		Brush.TintColor = FSlateColor(Fill);
		Brush.SetImageSize(FVector2f::ZeroVector);
		return Brush;
	}

	inline FSlateBrush MakeRoundedBoxBrush(const FLinearColor& Fill, float Radius,
		const FLinearColor& Outline = FLinearColor::Transparent, float OutlineWidth = 0.0f)
	{
		FSlateBrush Brush;
		Brush.DrawAs = ESlateBrushDrawType::RoundedBox;
		Brush.TintColor = FSlateColor(Fill);
		Brush.SetImageSize(FVector2f::ZeroVector);
		Brush.OutlineSettings = FSlateBrushOutlineSettings(Radius, FSlateColor(Outline), OutlineWidth);
		Brush.OutlineSettings.bUseBrushTransparency = true;
		return Brush;
	}
}
