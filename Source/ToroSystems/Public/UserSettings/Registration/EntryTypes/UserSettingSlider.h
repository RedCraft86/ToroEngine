// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UserSettingEntry.h"

/** Controls when the settings UI applies slider adjustments. */
enum class EUserSettingSliderType : uint8
{

	/** Apply adjustments as the slider moves. */
	Live = 0,

	/** Apply the adjustment when the interaction is committed. */
	Commit = 1
};

/**
 * Presents a float setting as a slider with a configurable range, step, and display precision.
 * Range and step configure the slider UI. Writes through the value API pass the supplied value to the binding.
 */
class FUserSettingSlider final : public TUserSettingValueEntry<FUserSettingSlider, float>
{
public:

	explicit FUserSettingSlider(const FName& InKey)
		: TUserSettingValueEntry(InKey)
	{
		Metadata.Type = EUserSettingEntryType::Slider;
	}

	/** Sets the slider bounds. Both must be finite and Min must be less than Max. */
	FUserSettingSlider& Range(float Min, float Max)
	{
		check(FMath::IsFinite(Min) && FMath::IsFinite(Max) && Min < Max);
		MinValue = Min;
		MaxValue = Max;
		return *this;
	}

	/** Sets the adjustment increment in setting units. Value must be finite and positive. */
	FUserSettingSlider& Step(float Value)
	{
		check(FMath::IsFinite(Value) && Value > 0.0f);
		SlideStep = Value;
		return *this;
	}

	/** Sets the number of decimal places shown. Value must be nonnegative. */
	FUserSettingSlider& NumDecimals(int32 Value)
	{
		check(Value >= 0);
		DecimalCount = Value;
		return *this;
	}

	/** Sets when the UI applies slider adjustments. */
	FUserSettingSlider& Type(EUserSettingSliderType Value)
	{
		SliderType = Value;
		return *this;
	}

	/** Returns the lower slider bound. */
	float GetMin() const
	{
		return MinValue;
	}

	/** Returns the upper slider bound. */
	float GetMax() const
	{
		return MaxValue;
	}

	/** Returns the adjustment increment in setting units. */
	float GetDelta() const
	{
		return SlideStep;
	}

	/** Returns the number of decimal places shown. */
	int32 GetNumDecimals() const
	{
		return DecimalCount;
	}

	/** Returns when the UI applies slider adjustments. */
	EUserSettingSliderType GetSliderType() const
	{
		return SliderType;
	}

private:

	float MinValue = 0.0f;
	float MaxValue = 1.0f;
	float SlideStep = 0.1f;
	int32 DecimalCount = 1;
	EUserSettingSliderType SliderType = EUserSettingSliderType::Live;
};
