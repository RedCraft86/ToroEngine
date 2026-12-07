// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserInterface/Styles/ToroTextStyles.h"
#include "UserInterface/Styles/ToroWidgetPalette.h"
#include "Styling/CoreStyle.h"

using namespace ToroEngine::UI;

namespace
{
	void SetTextDefaults(UCommonTextStyle& Style, const FLinearColor& Color,
		float Size = 16.0f, FName Typeface = TEXT("Regular"))
	{
		Style.Font = FCoreStyle::GetDefaultFontStyle(Typeface, Size);
		Style.Color = Color;
	}
}

UToroTextStyleTitle::UToroTextStyleTitle()
{
	SetTextDefaults(*this, Palette::Primary, 28.0f, TEXT("Medium"));
}

UToroTextStyleBody::UToroTextStyleBody()
{
	SetTextDefaults(*this, Palette::Primary);
}

UToroTextStyleMuted::UToroTextStyleMuted()
{
	SetTextDefaults(*this, Palette::Secondary, 14.0f);
}

UToroTextStyleHud::UToroTextStyleHud()
{
	SetTextDefaults(*this, Palette::Primary, 18.0f);
	ShadowOffset = FVector2D(1.0, 2.0);
	ShadowColor = FLinearColor::Black;
	bUsesDropShadow = true;
}

UToroTextStyleAccent::UToroTextStyleAccent()
{
	SetTextDefaults(*this, Palette::Accent, 16.0f, TEXT("Medium"));
}

UToroTextStyleDanger::UToroTextStyleDanger()
{
	SetTextDefaults(*this, Palette::Danger);
}

UToroTextStyleDisabled::UToroTextStyleDisabled()
{
	SetTextDefaults(*this, FLinearColor::FromSRGBColor(FColor(0x78, 0x79, 0x7A)));
}
