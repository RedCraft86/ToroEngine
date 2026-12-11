// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserInterface/Styles/ToroTextStyles.h"
#include "UserInterface/Styles/ToroWidgetPalette.h"
#include "Styling/CoreStyle.h"

using namespace ToroEngine::UI;

namespace
{
	const FString FontMaterialPath = TEXT("/ToroEngine/Widgets/Materials/M_TextGradient.M_TextGradient");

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
	const ConstructorHelpers::FObjectFinder<UMaterialInterface> FontMatFinder(*FontMaterialPath);
	if (FontMatFinder.Succeeded())
	{
		Font.FontMaterial = FontMatFinder.Object;
	}
}

UToroTextStyleBody::UToroTextStyleBody()
{
	SetTextDefaults(*this, Palette::Primary);
	const ConstructorHelpers::FObjectFinder<UMaterialInterface> FontMatFinder(*FontMaterialPath);
	if (FontMatFinder.Succeeded())
	{
		Font.FontMaterial = FontMatFinder.Object;
	}
}

UToroTextStyleMuted::UToroTextStyleMuted()
{
	SetTextDefaults(*this, Palette::Secondary, 14.0f);
	const ConstructorHelpers::FObjectFinder<UMaterialInterface> FontMatFinder(*FontMaterialPath);
	if (FontMatFinder.Succeeded())
	{
		Font.FontMaterial = FontMatFinder.Object;
	}
}

UToroTextStyleHud::UToroTextStyleHud()
{
	SetTextDefaults(*this, Palette::Primary, 18.0f);
	const ConstructorHelpers::FObjectFinder<UMaterialInterface> FontMatFinder(*FontMaterialPath);
	if (FontMatFinder.Succeeded())
	{
		Font.FontMaterial = FontMatFinder.Object;
	}

	ShadowOffset = FVector2D(1.0, 2.0);
	ShadowColor = FLinearColor::Black;
	bUsesDropShadow = true;
}

UToroTextStyleAccent::UToroTextStyleAccent()
{
	SetTextDefaults(*this, Palette::Accent, 16.0f, TEXT("Medium"));
	const ConstructorHelpers::FObjectFinder<UMaterialInterface> FontMatFinder(*FontMaterialPath);
	if (FontMatFinder.Succeeded())
	{
		Font.FontMaterial = FontMatFinder.Object;
	}
}

UToroTextStyleDanger::UToroTextStyleDanger()
{
	SetTextDefaults(*this, Palette::Danger);
	const ConstructorHelpers::FObjectFinder<UMaterialInterface> FontMatFinder(*FontMaterialPath);
	if (FontMatFinder.Succeeded())
	{
		Font.FontMaterial = FontMatFinder.Object;
	}
}

UToroTextStyleDisabled::UToroTextStyleDisabled()
{
	SetTextDefaults(*this, FColor::FromHex(TEXT("78797A")));
	const ConstructorHelpers::FObjectFinder<UMaterialInterface> FontMatFinder(*FontMaterialPath);
	if (FontMatFinder.Succeeded())
	{
		Font.FontMaterial = FontMatFinder.Object;
	}
}
