// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserInterface/UserInterfaceConfig.h"
#include "UserInterface/Styles/ToroWidgetPalette.h"
#include "Fonts/SlateFontInfo.h"
#include "UObject/Class.h"
#include "Engine/Font.h"
#include "Misc/Char.h"

#include "UserInterface/Bases/ToroMenuWidget.h"
#include "UserInterface/Widgets/ToroDialogWidget.h"
#include "UserInterface/Widgets/ToroPauseWidget.h"
#include "UserSettings/Widgets/ToroSettingsWidget.h"
#include "Inventory/Widgets/ToroInventoryWidget.h"
#include "Dialogue/ToroDialogueWidget.h"
#include "Cutscene/ToroCutsceneWidget.h"
#include "Tutorials/ToroTutorialWidget.h"
#include "GameScene/ToroLoadingWidget.h"
#include "UserInterface/Bases/ToroAutoWidget.h"
#include "UserInterface/Widgets/ToroNoticeWidget.h"
#include "UserInterface/Widgets/ToroCaptionWidget.h"
#include "UserInterface/Widgets/ToroFrameRateWidget.h"
#include "GameFlow/ToroObjectiveWidget.h"

#define NATIVE_MENU_WIDGET(Class, Path) \
	MenuWidgets.Add(Class::StaticClass(), FSoftClassPath(TEXT(Path)))

#define NATIVE_AUTO_WIDGET(Class, Path) \
	AutoWidgets.Add(Class::StaticClass(), FSoftClassPath(TEXT(Path)))

#define NATIVE_FONT_TYPE(Name, Path) \
	FontNameMap.Add(TEXT(#Name)) = FSoftObjectPath(TEXT(Path))

UUserInterfaceConfig::UUserInterfaceConfig()
	: MinReadDuration(2.0f)
	, CharsReadPerSecond(15.0f)
	, MenuWidgets(UToroMenuWidget::StaticClass())
	, AutoWidgets(UToroAutoWidget::StaticClass())
{
	NATIVE_MENU_WIDGET(UToroDialogWidget, "/ToroEngine/Widgets/WBP_ToroDialogWidget.WBP_ToroDialogWidget_C");
	NATIVE_MENU_WIDGET(UToroPauseWidget, "/ToroEngine/Widgets/WBP_ToroPauseWidget.WBP_ToroPauseWidget_C");
	NATIVE_MENU_WIDGET(UToroSettingsWidget, "/ToroEngine/Widgets/WBP_ToroSettingsWidget.WBP_ToroSettingsWidget_C");
	NATIVE_MENU_WIDGET(UToroInventoryWidget, "/ToroEngine/Widgets/WBP_ToroInventoryWidget.WBP_ToroInventoryWidget_C");
	NATIVE_MENU_WIDGET(UToroDialogueWidget, "/ToroEngine/Widgets/WBP_ToroDialogueWidget.WBP_ToroDialogueWidget_C");
	NATIVE_MENU_WIDGET(UToroCutsceneWidget, "/ToroEngine/Widgets/WBP_ToroCutsceneWidget.WBP_ToroCutsceneWidget_C");
	NATIVE_MENU_WIDGET(UToroTutorialWidget, "/ToroEngine/Widgets/WBP_ToroTutorialWidget.WBP_ToroTutorialWidget_C");
	NATIVE_MENU_WIDGET(UToroLoadingWidget, "/ToroEngine/Widgets/WBP_ToroLoadingWidget.WBP_ToroLoadingWidget_C");

	NATIVE_AUTO_WIDGET(UToroNoticeWidget, "/ToroEngine/Widgets/WBP_ToroNoticeWidget.WBP_ToroNoticeWidget_C");
	NATIVE_AUTO_WIDGET(UToroCaptionWidget, "/ToroEngine/Widgets/WBP_ToroCaptionWidget.WBP_ToroCaptionWidget_C");
	NATIVE_AUTO_WIDGET(UToroFrameRateWidget, "/ToroEngine/Widgets/WBP_ToroFrameRateWidget.WBP_ToroFrameRateWidget_C");
	NATIVE_AUTO_WIDGET(UToroObjectiveWidget, "/ToroEngine/Widgets/WBP_ToroObjectiveWidget.WBP_ToroObjectiveWidget_C");

	NATIVE_FONT_TYPE(roboto, "/Engine/EngineFonts/Roboto.Roboto");
	NATIVE_FONT_TYPE(droid_sans_mono, "/Engine/EngineFonts/DroidSansMono.DroidSansMono");
}

#undef NATIVE_FONT_TYPE
#undef NATIVE_AUTO_WIDGET
#undef NATIVE_MENU_WIDGET

float UUserInterfaceConfig::CalcReadingTime(const FText& Text, float ExtraTime) const
{
	if (Text.IsEmptyOrWhitespace())
	{
		return 0.0f;
	}

	float TotalWeight = 0.0f;
	const FString TextStr = Text.ToString();
	for (const TCHAR Char : TextStr)
	{
		switch (Char)
		{
		case TEXT('.'):
		case TEXT('?'):
		case TEXT('!'):
			TotalWeight += 1.5f;
			break;

		case TEXT(','):
		case TEXT(';'):
		case TEXT(':'):
			TotalWeight += 1.2f;
			break;

		case TEXT('\u2026'): // Ellipsis "…" match three weighted periods
			TotalWeight += 4.5f;
			break;

		default:
			TotalWeight += 1.0f;
			break;
		}
	}

	const float CalculatedTime = TotalWeight / FMath::Max(1.0f, CharsReadPerSecond);
	return FMath::Max(MinReadDuration, CalculatedTime) + FMath::Max(ExtraTime, 0.0f);
}

void UUserInterfaceConfig::ResolveFont(FSlateFontInfo& InOutFont, const FString& FontKey) const
{
	const FString FontName = FontKey.TrimStartAndEnd();
	const TSoftObjectPtr<UFont>* SoftFont = FontName.IsEmpty() ? nullptr : FontNameMap.Find(*FontName);
	if (const UFont* Font = SoftFont ? SoftFont->LoadSynchronous() : nullptr)
	{
		InOutFont.FontObject = Font;
	}
}

bool UUserInterfaceConfig::ResolveColor(FLinearColor& InOutColor, const FString& ColorKey) const
{
	const int32 TokenLength = ColorKey.Len();
	if (ColorKey.StartsWith(TEXT("#")) && (TokenLength == 4 || TokenLength == 7 || TokenLength == 9))
	{
		for (int32 i = 1; i < TokenLength; i++)
		{
			if (!FChar::IsHexDigit(ColorKey[i]))
			{
				return false;
			}
		}

		InOutColor = FColor::FromHex(ColorKey);
		return true;
	}

	if (const FColor* FoundColor = ColorNameMap.Find(*ColorKey))
	{
		InOutColor = *FoundColor;
		return true;
	}

	if (const FColor* FoundColor = ToroEngine::UI::Palette::ColorMap.Find(*ColorKey))
	{
		InOutColor = *FoundColor;
		return true;
	}

	FLinearColor ParsedColor;
	if (ParsedColor.InitFromString(ColorKey))
	{
		InOutColor = ParsedColor;
		return true;
	}

	return false;
}
