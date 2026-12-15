// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "CoreMinimal.h"
#include "SceneUtils.h"
#include "Scalability.h"
#include "Engine/Scene.h"
#include "GameplayTagContainer.h"
#include "UserSettingTypes.generated.h"

namespace EImageFidelityMode
{
	enum Type : uint8
	{
		None	= 0,
		FXAA	= 1,
		TAA		= 2,
		TSR		= 3,
		SMAA	= 4,
		CMAA2	= 5,
		FSR		= 6,
		XeSS	= 7,
		DLSS	= 8,
		MAX		= 9
	};

	/** Converts a stored value to a fidelity mode. Unrecognized values return None. */
	TOROSYSTEMS_API Type ParseValue(uint8 Value);

	/** Returns the localized short option label. */
	TOROSYSTEMS_API FText ToDisplayText(uint8 Value);

	/** Returns the localized full option name. */
	TOROSYSTEMS_API FText ToLongDisplayText(uint8 Value);

	/**
	 * Returns the base engine anti-aliasing method.
	 * FSR, XeSS, and DLSS use TSR as their base, and CMAA2 uses None.
	 * Enable the selected plugin separately.
	 */
	TOROSYSTEMS_API EAntiAliasingMethod ToNative(uint8 Value);

	/** Converts a built-in AA method to its matching option. Unmapped methods return None. */
	TOROSYSTEMS_API Type FromNative(EAntiAliasingMethod Value);
}

namespace ELumenActiveMode
{
	enum Type : uint8
	{
		Disabled	= 0,
		Lighting	= 1,
		Reflections	= 2,
		Enabled		= 3
	};

	/** Converts a stored value to an activation mode, clamping values above the range to Enabled. */
	TOROSYSTEMS_API Type ParseValue(uint8 Value);

	/** Returns a localized label describing which Lumen features the option enables. */
	TOROSYSTEMS_API FText ToDisplayText(uint8 Value);

	/** Returns whether the selected mode enables Lumen reflections. */
	TOROSYSTEMS_API bool SupportsReflections(uint8 Value);

	/** Returns whether the selected mode enables Lumen global illumination. */
	TOROSYSTEMS_API bool SupportsGlobalIllumination(uint8 Value);
}

namespace ELumenRayLightingMode
{
	enum Type : uint8
	{
		SurfaceCache		= 0,
		HitLighting			= 1,
		HitReflectionsOnly	= 2
	};

	/** Converts a stored value to a ray lighting mode, clamping values above the range to HitReflectionsOnly. */
	TOROSYSTEMS_API Type ParseValue(uint8 Value);

	/** Returns the localized ray lighting option label. */
	TOROSYSTEMS_API FText ToDisplayText(uint8 Value);

	/** Converts the option to a post-process override. Unrecognized values use the project default. */
	TOROSYSTEMS_API ELumenRayLightingModeOverride ToNative(uint8 Value);
}

namespace EUserScalabilityValue
{
	enum Type : uint8
	{
		Low			= 0,
		Medium		= 1,
		High		= 2,
		Epic		= 3,
		Cinematic	= 4,
		Custom		= 5
	};

	/** Returns the localized engine quality label. Values outside Low through Cinematic display as Custom. */
	TOROSYSTEMS_API FText ToDisplayText(uint8 Value);
}

/**
 * Stores the scalability values used when reverting user quality settings.
 * The baseline is persisted separately from the active scalability settings.
 */
struct TOROSYSTEMS_API FScalabilityBaseline final : Scalability::FQualityLevels
{
	using FQualityLevels::operator=;

	/**
	 * Reads the baseline from GameUserSettings config.
	 * Missing entries default to High quality and 100% resolution.
	 */
	void Load();

	/** Clamps the quality tiers and updates the baseline in the GameUserSettings config cache. */
	void Save();

private:

	void Validate();
};

/**
 * Stores the configured volume for a user settings audio channel.
 */
USTRUCT(BlueprintInternalUseOnly)
struct TOROSYSTEMS_API FUserAudioVolume final
{
	GENERATED_BODY()

	/** Gameplay tag identifying the audio channel. */
	UPROPERTY()
	FGameplayTag Channel;

	/** Volume as a percentage from 0 to 100. */
	UPROPERTY()
	float Volume;

	FUserAudioVolume()
		: Channel(FGameplayTag::EmptyTag)
		, Volume(0.0f)
	{}

	FUserAudioVolume(const FGameplayTag& InChannel, float InVolume)
		: Channel(InChannel)
		, Volume(InVolume)
	{}
};

#undef LOCTEXT_NAMESPACE
