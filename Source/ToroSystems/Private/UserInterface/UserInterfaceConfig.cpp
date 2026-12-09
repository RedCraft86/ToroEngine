// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserInterface/UserInterfaceConfig.h"
#include "UserInterface/Bases/ToroMenuWidget.h"
#include "UObject/Class.h"

#include "UserInterface/Widgets/ToroDialogWidget.h"

#define NATIVE_MENU_WIDGET(Class, Path) \
	MenuWidgets.Add(Class::StaticClass()) = FSoftClassPath(TEXT(Path))

#define NATIVE_AUTO_WIDGET(Path) \
	AutoWidgets.Add(TSoftClassPtr<UToroAutoWidget>(FSoftClassPath(TEXT(Path))))

UUserInterfaceConfig::UUserInterfaceConfig()
	: MinReadDuration(2.0f)
	, CharsReadPerSecond(15.0f)
{
	NATIVE_MENU_WIDGET(UToroDialogWidget, "/ToroEngine/Widgets/WBP_ToroDialogWidget.WBP_ToroDialogWidget_C");

	NATIVE_AUTO_WIDGET("/ToroEngine/Widgets/WBP_ToroNoticeWidget.WBP_ToroNoticeWidget_C");
}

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

TSubclassOf<UToroMenuWidget> UUserInterfaceConfig::GetMenuClass(const TSubclassOf<UToroMenuWidget>& BaseClass) const
{
	if (!BaseClass || !BaseClass->HasAnyClassFlags(CLASS_Native))
	{
		return nullptr;
	}

	const TSoftClassPtr<UToroMenuWidget> SoftBase(BaseClass);
	const TSoftClassPtr<UToroMenuWidget>* SoftClass = MenuWidgets.Find(SoftBase);
	if (!SoftClass || SoftClass->IsNull())
	{
		// If not provided, see if we can fall back to the base class
		return BaseClass->HasAnyClassFlags(CLASS_Abstract) ? nullptr : BaseClass;
	}

	const TSubclassOf<UToroMenuWidget> Class = SoftClass->LoadSynchronous();
	if (Class && Class->IsChildOf(BaseClass) && Class->HasAnyClassFlags(CLASS_CompiledFromBlueprint)
		&& !Class->HasAnyClassFlags(CLASS_Abstract | CLASS_Deprecated | CLASS_NewerVersionExists))
	{
		return Class;
	}

	return nullptr;
}
