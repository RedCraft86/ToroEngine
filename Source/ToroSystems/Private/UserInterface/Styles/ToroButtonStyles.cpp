// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserInterface/Styles/ToroButtonStyles.h"

#include "Styling/SlateBrush.h"
#include "UserInterface/Styles/ToroWidgetPalette.h"
#include "UserInterface/Styles/ToroTextStyles.h"
#include "UserInterface/Styles/ToroStyleBrushes.h"

using namespace ToroEngine::UI;

namespace
{
	void SetButtonDefaults(UCommonButtonStyle& Style, const FLinearColor& Fill,
		TSubclassOf<UCommonTextStyle> Label, TSubclassOf<UCommonTextStyle> SelectedLabel)
	{
		Style.bSingleMaterial = false;
		Style.NormalBase = MakeRoundedBoxBrush(Fill, 3.0f, Palette::Border, 1.0f);
		Style.NormalHovered = MakeRoundedBoxBrush(Palette::Hover, 3.0f, Palette::Border, 1.0f);
		Style.NormalPressed = MakeRoundedBoxBrush(Palette::Border, 3.0f);
		Style.SelectedBase = MakeRoundedBoxBrush(Palette::Hover, 3.0f, Palette::Accent, 2.0f);
		Style.SelectedHovered = Style.SelectedBase;
		Style.SelectedPressed = MakeRoundedBoxBrush(Palette::Border, 3.0f, Palette::Accent, 2.0f);
		Style.Disabled = MakeRoundedBoxBrush(Palette::Screen, 3.0f, Palette::Hover, 1.0f);
		Style.ButtonPadding = FMargin(4.0f, 2.0f);
		Style.MinHeight = 46;
		Style.NormalTextStyle = Label;
		Style.NormalHoveredTextStyle = Label;
		Style.SelectedTextStyle = SelectedLabel;
		Style.SelectedHoveredTextStyle = SelectedLabel;
		Style.DisabledTextStyle = UToroTextStyleDisabled::StaticClass();
	}
}

UToroButtonStyleDefault::UToroButtonStyleDefault()
{
	SetButtonDefaults(*this, Palette::Screen,
		UToroTextStyleBody::StaticClass(), UToroTextStyleAccent::StaticClass());
}

UToroButtonStyleFloating::UToroButtonStyleFloating()
{
	bSingleMaterial = false;
	NormalBase = MakeBoxBrush(FLinearColor::Transparent);
	NormalHovered = MakeBoxBrush(Palette::Hover.CopyWithNewOpacity(0.5f));
	NormalPressed = MakeBoxBrush(Palette::Border.CopyWithNewOpacity(0.5f));
	SelectedBase = MakeBoxBrush(Palette::Hover.CopyWithNewOpacity(0.25f));
	SelectedHovered = SelectedBase;
	SelectedPressed = MakeBoxBrush(Palette::Border.CopyWithNewOpacity(0.5f));
	Disabled = MakeBoxBrush(FLinearColor::Transparent);
	ButtonPadding = FMargin(4.0f, 2.0f);
	MinHeight = 46;
	NormalTextStyle = UToroTextStyleBody::StaticClass();
	NormalHoveredTextStyle = UToroTextStyleBody::StaticClass();
	SelectedTextStyle = UToroTextStyleAccent::StaticClass();
	SelectedHoveredTextStyle = UToroTextStyleAccent::StaticClass();
	DisabledTextStyle = UToroTextStyleDisabled::StaticClass();
}

UToroButtonStyleDanger::UToroButtonStyleDanger()
{
	SetButtonDefaults(*this, Palette::Screen,
		UToroTextStyleDanger::StaticClass(), UToroTextStyleDanger::StaticClass());
}

UToroButtonStyleContentOnly::UToroButtonStyleContentOnly()
{
	FSlateBrush NoBrush;
	NoBrush.DrawAs = ESlateBrushDrawType::NoDrawType;
	NoBrush.SetImageSize(FVector2f::ZeroVector);

	bSingleMaterial = false;
	NormalBase = NoBrush;
	NormalHovered = NoBrush;
	NormalPressed = NoBrush;
	SelectedBase = NoBrush;
	SelectedHovered = NoBrush;
	SelectedPressed = NoBrush;
	Disabled = NoBrush;
	ButtonPadding = FMargin(0.0f);
	CustomPadding = FMargin(0.0f);
}
