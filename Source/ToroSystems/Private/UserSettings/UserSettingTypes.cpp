// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserSettings/UserSettingTypes.h"
#include "Misc/ConfigCacheIni.h"

#define LOCTEXT_NAMESPACE "UserSettings"

EImageFidelityMode::Type EImageFidelityMode::ParseValue(uint8 Value)
{
	if (Value >= Type::None && Value < Type::MAX)
	{
		return static_cast<Type>(Value);
	}

	return Type::None;
}

FText EImageFidelityMode::ToDisplayText(uint8 Value)
{
	switch (Value)
	{
	case Type::None:
		return LOCTEXT("ImageFidelityNone", "None");
	case Type::FXAA:
		return LOCTEXT("ImageFidelityFXAA", "FXAA");
	case Type::TAA:
		return LOCTEXT("ImageFidelityTAA", "TAA");
	case Type::TSR:
		return LOCTEXT("ImageFidelityTSR", "TSR");
	case Type::SMAA:
		return LOCTEXT("ImageFidelitySMAA", "SMAA");
	case Type::CMAA2:
		return LOCTEXT("ImageFidelityCMAA2", "CMAA2");
	case Type::FSR:
		return LOCTEXT("ImageFidelityFSR", "FSR");
	case Type::XeSS:
		return LOCTEXT("ImageFidelityXeSS", "XeSS");
	case Type::DLSS:
		return LOCTEXT("ImageFidelityDLSS", "DLSS");
	default:
		return INVTEXT("[Unknown Entry]");
	}
}

FText EImageFidelityMode::ToLongDisplayText(uint8 Value)
{
	switch (Value)
	{
	case Type::None:
		return LOCTEXT("ImageFidelityLongNone", "No Anti-Aliasing");
	case Type::FXAA:
		return LOCTEXT("ImageFidelityLongFXAA", "Fast Approximate Anti-Aliasing");
	case Type::TAA:
		return LOCTEXT("ImageFidelityLongTAA", "Temporal Anti-Aliasing");
	case Type::TSR:
		return LOCTEXT("ImageFidelityLongTSR", "Temporal Super Resolution");
	case Type::SMAA:
		return LOCTEXT("ImageFidelityLongSMAA", "Subpixel Morphological Anti-Aliasing");
	case Type::CMAA2:
		return LOCTEXT("ImageFidelityLongCMAA2", "Conservative Morphological Anti-Aliasing 2");
	case Type::FSR:
		return LOCTEXT("ImageFidelityLongFSR", "AMD FidelityFX Super Resolution");
	case Type::XeSS:
		return LOCTEXT("ImageFidelityLongXeSS", "Intel Xe Super Sampling");
	case Type::DLSS:
		return LOCTEXT("ImageFidelityLongDLSS", "NVIDIA Deep Learning Super Sampling");
	default:
		return INVTEXT("[Unknown Entry]");
	}
}

EAntiAliasingMethod EImageFidelityMode::ToNative(uint8 Value)
{
	switch (Value)
	{
	case Type::FXAA:
		return AAM_FXAA;

	case Type::TAA:
		return AAM_TemporalAA;

	case Type::TSR:
	case Type::FSR:
	case Type::XeSS:
	case Type::DLSS:
		return AAM_TSR;

	case Type::SMAA:
		return AAM_SMAA;

	case Type::CMAA2:
		return AAM_None;

	default:
		return AAM_None;
	}
}

EImageFidelityMode::Type EImageFidelityMode::FromNative(EAntiAliasingMethod Value)
{
	switch (Value)
	{
	case AAM_FXAA:
		return Type::FXAA;
	case AAM_TemporalAA:
		return Type::TAA;
	case AAM_TSR:
		return Type::TSR;
	case AAM_SMAA:
		return Type::SMAA;
	default:
		return Type::None;
	}
}

ELumenActiveMode::Type ELumenActiveMode::ParseValue(uint8 Value)
{
	return static_cast<Type>(FMath::Clamp(Value, Type::Disabled, Type::Enabled));
}

FText ELumenActiveMode::ToDisplayText(uint8 Value)
{
	switch (Value)
	{
	case Type::Disabled:
		return LOCTEXT("LumenActiveDisabled", "Disabled");
	case Type::Lighting:
		return LOCTEXT("LumenActiveLighting", "Lighting Only");
	case Type::Reflections:
		return LOCTEXT("LumenActiveReflection", "Reflections Only");
	case Type::Enabled:
		return LOCTEXT("LumenActiveEnabled", "Lighting & Reflections");
	default:
		return INVTEXT("[Unknown Entry]");
	}
}

bool ELumenActiveMode::SupportsReflections(uint8 Value)
{
	return Value == Type::Reflections || Value == Type::Enabled;
}

bool ELumenActiveMode::SupportsGlobalIllumination(uint8 Value)
{
	return Value == Type::Lighting || Value == Type::Enabled;
}

ELumenRayLightingMode::Type ELumenRayLightingMode::ParseValue(uint8 Value)
{
	return static_cast<Type>(FMath::Clamp(Value, Type::SurfaceCache, Type::HitReflectionsOnly));
}

FText ELumenRayLightingMode::ToDisplayText(uint8 Value)
{
	switch (Value)
	{
	case Type::SurfaceCache:
		return LOCTEXT("LumenRayLightingSurfaceCache", "Surface Cache");
	case Type::HitLighting:
		return LOCTEXT("LumenRayLightingHitLighting", "Hit Lighting");
	case Type::HitReflectionsOnly:
		return LOCTEXT("LumenRayLightingHitReflectionsOnly", "Hit Lighting for Reflections");
	default:
		return INVTEXT("[Unknown Entry]");
	}
}

ELumenRayLightingModeOverride ELumenRayLightingMode::ToNative(uint8 Value)
{
	switch (Value)
	{
	case Type::SurfaceCache:
		return ELumenRayLightingModeOverride::SurfaceCache;
	case Type::HitLighting:
		return ELumenRayLightingModeOverride::HitLighting;
	case Type::HitReflectionsOnly:
		return ELumenRayLightingModeOverride::HitLightingForReflections;
	default:
		return ELumenRayLightingModeOverride::Default;
	}
}

FText EUserScalabilityValue::ToDisplayText(uint8 Value)
{
	if (Value >= Type::Low && Value <= Type::Cinematic)
	{
		return Scalability::GetQualityLevelText(Value, Type::Cinematic + 1);
	}

	return NSLOCTEXT("Scalability", "QualityCustomLabel", "Custom");
}

void FScalabilityBaseline::Load()
{
	ResolutionQuality = GConfig->GetFloatOrDefault(
		TEXT("ScalabilityBaseline"),
		TEXT("base.ResolutionQuality"),
		100.0f,
		GGameUserSettingsIni
	);

	auto LoadInt = [](const TCHAR* Key, int32& Value)
	{
		Value = GConfig->GetIntOrDefault(
			TEXT("ScalabilityBaseline"), Key,
			EUserScalabilityValue::High,
			GGameUserSettingsIni
		);
	};

	LoadInt(TEXT("base.ViewDistanceQuality"), ViewDistanceQuality);
	LoadInt(TEXT("base.AntiAliasingQuality"), AntiAliasingQuality);
	LoadInt(TEXT("base.ShadowQuality"), ShadowQuality);
	LoadInt(TEXT("base.GlobalIlluminationQuality"), GlobalIlluminationQuality);
	LoadInt(TEXT("base.ReflectionQuality"), ReflectionQuality);
	LoadInt(TEXT("base.PostProcessQuality"), PostProcessQuality);
	LoadInt(TEXT("base.TextureQuality"), TextureQuality);
	LoadInt(TEXT("base.EffectsQuality"), EffectsQuality);
	LoadInt(TEXT("base.FoliageQuality"), FoliageQuality);
	LoadInt(TEXT("base.ShadingQuality"), ShadingQuality);
	LoadInt(TEXT("base.LandscapeQuality"), LandscapeQuality);

	Validate();
}

void FScalabilityBaseline::Save()
{
	Validate();

	GConfig->SetFloat(
		TEXT("ScalabilityBaseline"),
		TEXT("base.ResolutionQuality"),
		ResolutionQuality,
		GGameUserSettingsIni
	);

	auto SaveInt = [](const TCHAR* Key, int32 Value)
	{
		GConfig->SetInt(TEXT("ScalabilityBaseline"), Key, Value, GGameUserSettingsIni);
	};

	SaveInt(TEXT("base.ViewDistanceQuality"), ViewDistanceQuality);
	SaveInt(TEXT("base.AntiAliasingQuality"), AntiAliasingQuality);
	SaveInt(TEXT("base.ShadowQuality"), ShadowQuality);
	SaveInt(TEXT("base.GlobalIlluminationQuality"), GlobalIlluminationQuality);
	SaveInt(TEXT("base.ReflectionQuality"), ReflectionQuality);
	SaveInt(TEXT("base.PostProcessQuality"), PostProcessQuality);
	SaveInt(TEXT("base.TextureQuality"), TextureQuality);
	SaveInt(TEXT("base.EffectsQuality"), EffectsQuality);
	SaveInt(TEXT("base.FoliageQuality"), FoliageQuality);
	SaveInt(TEXT("base.ShadingQuality"), ShadingQuality);
	SaveInt(TEXT("base.LandscapeQuality"), LandscapeQuality);
}

void FScalabilityBaseline::Validate()
{
	ResolutionQuality = FMath::Clamp(
		ResolutionQuality,
		FMath::Max(1.0f, Scalability::MinResolutionScale),
		Scalability::MaxResolutionScale
	);

	auto ValidateInt = [](int32& Value,
		int32 Min = EUserScalabilityValue::Low,
		int32 Max = EUserScalabilityValue::Cinematic)
	{
		Value = FMath::Clamp(Value, Min, Max);
	};

	ValidateInt(ViewDistanceQuality);
	ValidateInt(AntiAliasingQuality);
	ValidateInt(ShadowQuality);
	ValidateInt(GlobalIlluminationQuality);
	ValidateInt(ReflectionQuality);
	ValidateInt(PostProcessQuality);
	ValidateInt(TextureQuality);
	ValidateInt(EffectsQuality);
	ValidateInt(FoliageQuality);
	ValidateInt(ShadingQuality);
	ValidateInt(LandscapeQuality);
}

#undef LOCTEXT_NAMESPACE
