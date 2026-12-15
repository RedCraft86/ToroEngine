// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserSettings/Registration/UserSettingMetadata.h"

#define LOCTEXT_NAMESPACE "UserSettings"

FText EUserSettingImpact::ToDisplayText(uint8 Value)
{
	switch (Value)
	{
	case Type::None:
		return LOCTEXT("ImpactNone", "No Impact");
	case Type::Low:
		return LOCTEXT("ImpactLow", "Low Impact");
	case Type::Medium:
		return LOCTEXT("ImpactMedium", "Medium Impact");
	case Type::High:
		return LOCTEXT("ImpactHigh", "High Impact");
	default:
		return INVTEXT("[Unknown Impact]");
	}
}

FLinearColor FUserSettingMetadata::GetImpactColor() const
{
	switch (Impact)
	{
	case EUserSettingImpact::None:
		return FLinearColor(0.5f, 0.5f, 0.5f, 1.0f);
	case EUserSettingImpact::Low:
		return FLinearColor(0.2f, 1.0f, 0.2f, 1.0f);
	case EUserSettingImpact::Medium:
		return FLinearColor(1.0f, 1.0f, 0.2f, 1.0f);
	case EUserSettingImpact::High:
		return FLinearColor(1.0f, 0.2f, 0.2f, 1.0f);
	default:
		return FLinearColor(1.0f, 1.0f, 1.0f, 1.0f);
	}
}
#undef LOCTEXT_NAMESPACE