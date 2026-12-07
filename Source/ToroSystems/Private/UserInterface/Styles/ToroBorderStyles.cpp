// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserInterface/Styles/ToroBorderStyles.h"
#include "UserInterface/Styles/ToroWidgetPalette.h"
#include "UserInterface/Styles/ToroStyleBrushes.h"

using namespace ToroEngine::UI;

UToroBorderStylePanel::UToroBorderStylePanel()
{
	Background = MakeRoundedBoxBrush(Palette::Panel, 4.0f, Palette::Border, 2.0f);
}

UToroBorderStyleHud::UToroBorderStyleHud()
{
	Background = MakeBoxBrush(Palette::Screen.CopyWithNewOpacity(0.4f));
}
