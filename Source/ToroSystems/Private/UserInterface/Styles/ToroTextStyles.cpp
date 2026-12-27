// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserInterface/Styles/ToroTextStyles.h"
#include "UserInterface/Styles/ToroWidgetPalette.h"
#include "UObject/ConstructorHelpers.h"
#include "Styling/CoreStyle.h"
#include "Engine/Font.h"

using namespace ToroEngine::UI;

namespace
{
	const FString FontPath = TEXT("/Engine/EngineFonts/Roboto.Roboto");
	const FString FontMaterialPath = TEXT("/ToroEngine/Widgets/Materials/M_TextGradient.M_TextGradient");

	void SetTextDefaults(UCommonTextStyle& Style, const FLinearColor& Color,
		float Size = 16.0f, FName Typeface = TEXT("Regular"))
	{
		Style.Font = FCoreStyle::GetDefaultFontStyle(Typeface, Size);
		Style.Color = Color;

		static const ConstructorHelpers::FObjectFinder<UFont> FontFinder(*FontPath);
		if (FontFinder.Succeeded())
		{
			Style.Font.FontObject = FontFinder.Object;
		}

		static const ConstructorHelpers::FObjectFinder<UMaterialInterface> FontMatFinder(*FontMaterialPath);
		if (FontMatFinder.Succeeded())
		{
			Style.Font.FontMaterial = FontMatFinder.Object;
		}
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
	SetTextDefaults(*this, FColor::FromHex(TEXT("78797A")));
}
