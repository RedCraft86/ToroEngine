// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

enum class EUserSettingEntryType : uint8
{
	Category	= 0,
	Action		= 1,
	Slider		= 2,
	Picker		= 3
};

namespace EUserSettingImpact
{
	enum Type : uint8
	{
		None	= 0,
		Low		= 1,
		Medium	= 2,
		High	= 3,
	};

	TOROSYSTEMS_API FText ToDisplayText(uint8 Value);
}

struct TOROSYSTEMS_API FUserSettingMetadata
{
	FText DisplayName = FText::GetEmpty();
	FText Description = FText::GetEmpty();
	EUserSettingImpact::Type Impact = EUserSettingImpact::None;
	EUserSettingEntryType Type = EUserSettingEntryType::Category;

	FLinearColor GetImpactColor() const;
};
