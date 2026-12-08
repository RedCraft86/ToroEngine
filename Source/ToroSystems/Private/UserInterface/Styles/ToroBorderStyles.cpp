// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserInterface/Styles/ToroBorderStyles.h"
#include "UserInterface/Styles/ToroWidgetPalette.h"
#include "UserInterface/Styles/ToroStyleBrushes.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

using namespace ToroEngine::UI;

UToroBorderStylePanel::UToroBorderStylePanel()
{
	Background = MakeRoundedBoxBrush(Palette::Panel, 4.0f, Palette::Border, 2.0f);
}

UToroBorderStyleHud::UToroBorderStyleHud()
{
	Background = MakeBoxBrush(Palette::Screen.CopyWithNewOpacity(0.4f));
}

UToroBorderStyleTextShadow::UToroBorderStyleTextShadow()
{
	static const ConstructorHelpers::FObjectFinder<UMaterialInterface> TextShadowMaterial(
		TEXT("/ToroEngine/Widgets/Materials/M_TextShadow.M_TextShadow"));
	if (TextShadowMaterial.Succeeded())
	{
		Background.DrawAs = ESlateBrushDrawType::Image;
		Background.SetResourceObject(TextShadowMaterial.Object);
		Background.TintColor = Palette::Screen.CopyWithNewOpacity(0.5f);
	}
	else
	{
		Background = MakeRoundedBoxBrush(Palette::Screen, 6.0f);
	}
}
