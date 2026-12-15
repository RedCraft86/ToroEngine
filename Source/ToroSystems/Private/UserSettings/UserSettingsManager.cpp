// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserSettings/UserSettingsManager.h"
#include "UserSettings/UserSettingsConfig.h"
#include "UserSettings/UserSettingTags.h"
#include "UserInterface/Widgets/ToroDialogWidget.h"
#include "GameWorld/ToroWorldSettings.h"
#include "GameWorld/WorldPostProcess.h"
#include "Libraries/ToroCVarLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "AudioModulationStatics.h"
#include "SoundControlBusMix.h"
#include "ThirdParty/RobAccess.h"
#include "Utilities/ToroLogging.h"

namespace
{
	float FixupFloatValue(float Value, float Min, float Max, float Fallback)
	{
		return FMath::IsFinite(Value) ? FMath::Clamp(Value, Min, Max) : Fallback;
	}
}

ROB_DEFINE_VAR(
	UGameUserSettings,
	OnGameUserSettingsUINeedsUpdate,
	FOnGameUserSettingsUINeedsUpdate
);

#define LOCTEXT_NAMESPACE "UserSettings"

UUserSettingsManager::UUserSettingsManager()
{
	UUserSettingsManager::SetToDefaults();
}

UUserSettingsManager* UUserSettingsManager::GetUserSettingsManagerByClass(TSubclassOf<UUserSettingsManager> Class)
{
	if (IsRunningDedicatedServer())
	{
		return nullptr;
	}

	UUserSettingsManager* FoundObj = Cast<UUserSettingsManager>(GetGameUserSettings());
	if (!IsValid(FoundObj) || (IsValid(Class) && !FoundObj->IsA(Class)))
	{
		return nullptr;
	}

	return FoundObj;
}

void UUserSettingsManager::RevertAllScalabilitySettings()
{
	const float ResolutionScale = ScalabilityQuality.ResolutionQuality;
	ScalabilityQuality = ScalabilityBaseline;
	ScalabilityQuality.ResolutionQuality = ResolutionScale;
	RequestUIUpdate();
}

bool UUserSettingsManager::IsAtScalabilityBaseline() const
{
	Scalability::FQualityLevels Baseline = ScalabilityBaseline;
	Baseline.ResolutionQuality = ScalabilityQuality.ResolutionQuality;
	return ScalabilityQuality == Baseline;
}

float UUserSettingsManager::GetSensitivityX() const
{
	return SensitivityX;
}

void UUserSettingsManager::SetSensitivityX(float InValue)
{
	SensitivityX = FixupFloatValue(InValue, 0.2f, 5.0f, 1.0f);
}

float UUserSettingsManager::GetSensitivityY() const
{
	return SensitivityY;
}

void UUserSettingsManager::SetSensitivityY(float InValue)
{
	SensitivityY = FixupFloatValue(InValue, 0.2f, 5.0f, 1.0f);
}

bool UUserSettingsManager::GetInvertMouseX() const
{
	return bInvertMouseX;
}

void UUserSettingsManager::SetInvertMouseX(bool InValue)
{
	bInvertMouseX = InValue;
}

bool UUserSettingsManager::GetInvertMouseY() const
{
	return bInvertMouseY;
}

void UUserSettingsManager::SetInvertMouseY(bool InValue)
{
	bInvertMouseY = InValue;
}

float UUserSettingsManager::GetSmoothTurning() const
{
	return SmoothTurning;
}

void UUserSettingsManager::SetSmoothTurning(float InValue)
{
	SmoothTurning = FixupFloatValue(InValue, 0.0f, 1.0f, 1.0f);
}

float UUserSettingsManager::GetBrightness() const
{
	return Brightness;
}

void UUserSettingsManager::SetBrightness(float InValue)
{
	Brightness = FixupFloatValue(InValue, 20.0f, 80.0f, 50.0f);
	ApplyBrightness();
}

EImageFidelityMode::Type UUserSettingsManager::GetImageFidelityMode() const
{
	return EImageFidelityMode::ParseValue(ImageFidelityMode);
}

void UUserSettingsManager::SetImageFidelityMode(EImageFidelityMode::Type InValue)
{
	ImageFidelityMode = InValue;
	ApplyFidelitySettings();
	RequestUIUpdate();
}

float UUserSettingsManager::GetTSRPercentage() const
{
	return TSRPercentage;
}

void UUserSettingsManager::SetTSRPercentage(float InValue)
{
	TSRPercentage = FixupFloatValue(InValue, 10.0f, 200.0f, 100.0f);
	ApplyFidelitySettings();
}

int32 UUserSettingsManager::GetMotionBlurAmount() const
{
	return MotionBlurAmount;
}

void UUserSettingsManager::SetMotionBlurAmount(int32 InValue)
{
	MotionBlurAmount = FMath::Clamp(InValue, 0, 3);
}

ELumenActiveMode::Type UUserSettingsManager::GetLumenActiveMode() const
{
	return ELumenActiveMode::ParseValue(LumenActiveMode);
}

void UUserSettingsManager::SetLumenActiveMode(ELumenActiveMode::Type InValue)
{
	LumenActiveMode = InValue;
	ApplyLumenSettings();
}

ELumenRayLightingMode::Type UUserSettingsManager::GetLumenRayLightingMode() const
{
	return ELumenRayLightingMode::ParseValue(LumenRayLightingMode);
}

void UUserSettingsManager::SetLumenRayLightingMode(ELumenRayLightingMode::Type InValue)
{
	LumenRayLightingMode = InValue;
	ApplyLumenSettings();
}

float UUserSettingsManager::GetAudioVolume(const FGameplayTag& Channel) const
{
	if (!UserSettingTags::IsCategory(Channel, UserSettingTags::Audio))
	{
		return 0.0f;
	}

	if (const FUserAudioVolume* FoundVolume = AudioVolumes.FindByPredicate(
		[Channel](const FUserAudioVolume& Flag)
		{
			return Flag.Channel == Channel;
		}))
	{
		return FoundVolume->Volume;
	}

	return 100.0f;
}

void UUserSettingsManager::SetAudioVolume(const FGameplayTag& Channel, float InVolume)
{
	if (!UserSettingTags::IsCategory(Channel, UserSettingTags::Audio))
	{
		return;
	}

	const float SanitizedValue = FixupFloatValue(InVolume, 0.0f, 100.0f, 100.0f);
	if (FUserAudioVolume* FoundVolume = AudioVolumes.FindByPredicate(
		[Channel](const FUserAudioVolume& Flag)
		{
			return Flag.Channel == Channel;
		}))
	{
		FoundVolume->Volume = SanitizedValue;
	}
	else
	{
		AudioVolumes.Emplace(Channel, SanitizedValue);
	}

	ApplyAudioVolume(Channel);
}

const FScalabilityBaseline& UUserSettingsManager::GetScalabilityBaseline() const
{
	return ScalabilityBaseline;
}

bool UUserSettingsManager::Initialize(UGameInstance& GameInst)
{
	bool bApply = false;
	bool bIsFirstLoad = false;
	if (!GameInstance.IsValid())
	{
		bApply = true;
		GameInstance = &GameInst;

		// Generate these options here in case it lags later on
		GenerateResolutionOptions();

		LoadSettings(true);
		ValidateSettings();
		if (bFirstLoad)
		{
			bFirstLoad = false;
			bIsFirstLoad = true;

			RunHardwareBenchmark(10, 0.6f, 0.6f);

			const FResolutionOption& Option = GetDefaultResolutionOption();
			SetScreenResolution(Option.Key);
			SetFullscreenMode(Option.Value);
			ConfirmVideoMode();
		}
	}

	WorldSettings = AToroWorldSettings::Get(&GameInst);

	const UUserSettingsConfig& Config = UUserSettingsConfig::Get();
	USoundControlBusMix* ControlBusMix = Config.AudioMix.LoadSynchronous();
	if (IsValid(ControlBusMix) && !UAudioModulationStatics::IsControlBusMixActive(&GameInst, ControlBusMix))
	{
		UAudioModulationStatics::ActivateBusMix(&GameInst, ControlBusMix);
	}

	if (bApply)
	{
		ApplySettings(false);
	}

	return bIsFirstLoad;
}

UUserSettingsManager::FResolutionOption UUserSettingsManager::GetResolutionOption() const
{
	return {GetScreenResolution(), GetFullscreenMode()};
}

void UUserSettingsManager::SetResolutionOption(const FResolutionOption& InOption)
{
	if (!OldResolution.IsSet())
	{
		OldResolution = GetResolutionOption();
	}

	SetScreenResolution(InOption.Key);
	SetFullscreenMode(InOption.Value);
	ApplyResolutionSettings(false);

	auto* Response = UToroDialogWidget::Create(this,
		LOCTEXT("ResolutionConfirmTitle", "Accept Resolution Setting?"),
		LOCTEXT("ResolutionConfirmBody",
			"Do you want to accept the current settings?\n"
			"This will automatically revert after 5 seconds."),
		{
			LOCTEXT("ResolutionRevert", "Revert"),
			LOCTEXT("ResolutionAccept", "Accept")
		},
		true,
		0
	);

	if (Response)
	{
		Response->BindUObject(this, &UUserSettingsManager::OnResolutionDialogClosed);
	}
	else
	{
		OnResolutionDialogClosed(INDEX_NONE);
	}
}

const UUserSettingsManager::FResolutionOption& UUserSettingsManager::GetDefaultResolutionOption() const
{
	static FResolutionOption Resolution{GetDesktopResolution(), EWindowMode::WindowedFullscreen};
	return Resolution;
}

const TArray<UUserSettingsManager::FResolutionOption>& UUserSettingsManager::GenerateResolutionOptions() const
{
	static TArray<FResolutionOption> Resolutions;
	if (Resolutions.IsEmpty())
	{
		TArray<FIntPoint> FullscreenResolutions;
		UKismetSystemLibrary::GetSupportedFullscreenResolutions(FullscreenResolutions);
		for (const FIntPoint& Res : FullscreenResolutions)
		{
			Resolutions.AddUnique({Res, EWindowMode::Fullscreen});
		}

		TArray<FIntPoint> WindowedResolutions;
		UKismetSystemLibrary::GetConvenientWindowedResolutions(WindowedResolutions);
		for (const FIntPoint& Res : WindowedResolutions)
		{
			Resolutions.AddUnique({Res, EWindowMode::Windowed});
		}

		Resolutions.AddUnique(GetDefaultResolutionOption());

		Resolutions.Sort([](const FResolutionOption& A, const FResolutionOption& B) -> bool
		{
			const int64 PixelsA = static_cast<int64>(A.Key.X) * static_cast<int64>(A.Key.Y);
			const int64 PixelsB = static_cast<int64>(B.Key.X) * static_cast<int64>(B.Key.Y);
			if (PixelsA != PixelsB)
			{
				return PixelsA > PixelsB;
			}

			if (A.Key.X != B.Key.X)
			{
				return A.Key.X > B.Key.X;
			}

			if (A.Key.Y != B.Key.Y)
			{
				return A.Key.Y > B.Key.Y;
			}

			return A.Value < B.Value;
		});
	}

	return Resolutions;
}

UWorld* UUserSettingsManager::GetWorld() const
{
	return GameInstance.IsValid()
		? GameInstance->GetWorld()
		: Super::GetWorld();
}

void UUserSettingsManager::SetToDefaults()
{
	Super::SetToDefaults();

	bUseVSync = true;
	FrameRateLimit = 60.0f;

	bFirstLoad = true;

	SensitivityX = 1.0f;
	SensitivityY = 1.0f;
	bInvertMouseX = false;
	bInvertMouseY = false;
	SmoothTurning = 1.0f;
	Brightness = 50.0f;
	MotionBlurAmount = 1;
	LumenActiveMode = ELumenActiveMode::Enabled;
	LumenRayLightingMode = ELumenRayLightingMode::SurfaceCache;
	ImageFidelityMode = EImageFidelityMode::TAA;
	TSRPercentage = 100.0f;
	AudioVolumes.Reset();
}

void UUserSettingsManager::ValidateSettings()
{
	Super::ValidateSettings();

	SetSensitivityX(SensitivityX);
	SetSensitivityY(SensitivityY);
	SetSmoothTurning(SmoothTurning);

	SetBrightness(Brightness);

	SetMotionBlurAmount(MotionBlurAmount);
	LumenActiveMode = ELumenActiveMode::ParseValue(LumenActiveMode);
	LumenRayLightingMode = ELumenRayLightingMode::ParseValue(LumenRayLightingMode);

	ImageFidelityMode = EImageFidelityMode::ParseValue(ImageFidelityMode);
	SetTSRPercentage(TSRPercentage);

	for (auto It = AudioVolumes.CreateIterator(); It; ++It)
	{
		if (!UserSettingTags::IsCategory(It->Channel, UserSettingTags::Audio))
		{
			It.RemoveCurrentSwap();
		}
		else
		{
			It->Volume = FixupFloatValue(It->Volume, 0.0f, 100.0f, 100.0f);
		}
	}

	{
		float SnappedLimit = 0.0f; // Start uncapped
		const float RequestedLimit = GetFrameRateLimit();
		if (FMath::IsFinite(RequestedLimit) && RequestedLimit > 0.0f && RequestedLimit <= 150.0f)
		{
			if (RequestedLimit <= 45.0f)
			{
				SnappedLimit = 30.0f;
			}
			else if (RequestedLimit <= 90.0f)
			{
				SnappedLimit = 60.0f;
			}
			else
			{
				SnappedLimit = 120.0f;
			}
		}
		SetFrameRateLimit(SnappedLimit);
	}
}

void UUserSettingsManager::ApplyNonResolutionSettings()
{
	Super::ApplyNonResolutionSettings();

	ApplyBrightness();
	ApplyMotionBlur();
	ApplyLumenSettings();
	ApplyFidelitySettings();

	const UUserSettingsConfig& Config = UUserSettingsConfig::Get();
	for (const TPair<FGameplayTag, TSoftObjectPtr<USoundControlBus>>& Channel : Config.AudioChannels)
	{
		ApplyAudioVolume(Channel.Key);
	}

	OnSettingsAppliedEvent.Broadcast();
}

int32 UUserSettingsManager::GetOverallScalabilityLevel() const
{
	const int32 Level = ScalabilityQuality.ViewDistanceQuality;
	Scalability::FQualityLevels Preset;
	Preset.SetFromSingleQualityLevel(Level);
	Preset.ResolutionQuality = ScalabilityQuality.ResolutionQuality;
	return ScalabilityQuality == Preset ? Level : INDEX_NONE;
}

void UUserSettingsManager::SetOverallScalabilityLevel(int32 Value)
{
	if (Value >= EUserScalabilityValue::Low && Value <= EUserScalabilityValue::Cinematic)
	{
		const float ResolutionScale = ScalabilityQuality.ResolutionQuality;
		Super::SetOverallScalabilityLevel(Value);
		ScalabilityQuality.ResolutionQuality = ResolutionScale;
		RequestUIUpdate();
	}
}

void UUserSettingsManager::RunHardwareBenchmark(int32 WorkScale, float CPUScale, float GPUScale)
{
	const float ResolutionScale = ScalabilityQuality.ResolutionQuality;
	Super::RunHardwareBenchmark(WorkScale, CPUScale, GPUScale);
	ScalabilityQuality.ResolutionQuality = ResolutionScale;
	ScalabilityBaseline = ScalabilityQuality;
	ScalabilityBaseline.Save();
	RequestUIUpdate();
}

void UUserSettingsManager::LoadSettings(bool bForceReload)
{
	Super::LoadSettings(bForceReload);
	ScalabilityBaseline.Load();
}

FOnGameUserSettingsUINeedsUpdate& UUserSettingsManager::GetOnUIUpdate()
{
	return this->*RobAccess(UGameUserSettings, OnGameUserSettingsUINeedsUpdate);
}

void UUserSettingsManager::ApplyBrightness() const
{
	UToroCVarLibrary::SetCVarFloat(TEXT("r.Color.Mid"), Brightness * 0.01f);
}

void UUserSettingsManager::ApplyMotionBlur() const
{
	const float MotionBlurValue = static_cast<float>(MotionBlurAmount) * 0.25f;
	if (UWorldPostProcess* WPP = WorldSettings.IsValid() ? WorldSettings->GetPostProcess() : nullptr)
	{
		WPP->Settings.bOverride_MotionBlurAmount = true;
		WPP->Settings.MotionBlurAmount = MotionBlurValue;
		UToroCVarLibrary::SetCVarFloat(TEXT("r.MotionBlur.Amount"), -1.0f);
	}
	else
	{
		UToroCVarLibrary::SetCVarFloat(TEXT("r.MotionBlur.Amount"), MotionBlurValue);
	}
}

void UUserSettingsManager::ApplyLumenSettings() const
{
	UToroCVarLibrary::SetCVarBool(TEXT("r.Lumen.DiffuseIndirect.Allow"),
		ELumenActiveMode::SupportsGlobalIllumination(LumenActiveMode)
	);

	UToroCVarLibrary::SetCVarBool(TEXT("r.Lumen.Reflections.Allow"),
		ELumenActiveMode::SupportsReflections(LumenActiveMode)
	);

	UToroCVarLibrary::SetCVarInt(TEXT("r.DynamicGlobalIlluminationMethod"),
		ELumenActiveMode::SupportsGlobalIllumination(LumenActiveMode)
		? static_cast<int32>(EDynamicGlobalIlluminationMethod::Lumen)
		: static_cast<int32>(EDynamicGlobalIlluminationMethod::None)
	);

	UToroCVarLibrary::SetCVarInt(TEXT("r.ReflectionMethod"),
		ELumenActiveMode::SupportsReflections(LumenActiveMode)
		? static_cast<int32>(EReflectionMethod::Lumen)
		: static_cast<int32>(EReflectionMethod::ScreenSpace)
	);

	UToroCVarLibrary::SetCVarInt(TEXT("r.Lumen.HardwareRayTracing.LightingMode"), LumenRayLightingMode);

	if (UWorldPostProcess* WPP = WorldSettings.IsValid() ? WorldSettings->GetPostProcess() : nullptr)
	{
		WPP->Settings.bOverride_DynamicGlobalIlluminationMethod = true;
		WPP->Settings.DynamicGlobalIlluminationMethod =
			ELumenActiveMode::SupportsGlobalIllumination(LumenActiveMode)
			? EDynamicGlobalIlluminationMethod::Lumen
			: EDynamicGlobalIlluminationMethod::None;

		WPP->Settings.bOverride_ReflectionMethod = true;
		WPP->Settings.ReflectionMethod =
			ELumenActiveMode::SupportsReflections(LumenActiveMode)
			? EReflectionMethod::Lumen
			: EReflectionMethod::ScreenSpace;

		WPP->Settings.bOverride_LumenRayLightingMode = true;
		WPP->Settings.LumenRayLightingMode = ELumenRayLightingMode::ToNative(LumenRayLightingMode);
	}
}

void UUserSettingsManager::ApplyFidelitySettings() const
{
	if (ImageFidelityMode == EImageFidelityMode::CMAA2)
	{
		TORO_LOG(Warning,
			TEXT("ToroEngine currently does not support CMAA2 yet. Falling back to None")
		);
	}
	if (ImageFidelityMode >= EImageFidelityMode::FSR)
	{
		TORO_LOG(Warning,
			TEXT("ToroEngine currently does not currently support FSR, XeSS, or DLSS yet. Falling back to TSR.")
		);
	}

	UToroCVarLibrary::SetCVarInt(TEXT("r.AntiAliasingMethod"), EImageFidelityMode::ToNative(ImageFidelityMode));

	UToroCVarLibrary::SetCVarFloat(TEXT("r.ScreenPercentage"),
		ImageFidelityMode == EImageFidelityMode::TSR ? TSRPercentage : ScalabilityQuality.ResolutionQuality
	);
}

void UUserSettingsManager::ApplyAudioVolume(const FGameplayTag& Channel) const
{
	if (!GetWorld() || !UserSettingTags::IsCategory(Channel, UserSettingTags::Audio))
	{
		return;
	}

	const UUserSettingsConfig& Config = UUserSettingsConfig::Get();
	if (USoundControlBusMix* Mix = Config.AudioMix.LoadSynchronous())
	{
		const float Volume = GetAudioVolume(Channel);
		if (USoundControlBus* Bus = Config.GetAudioChannel(Channel))
		{
			TArray<FSoundControlBusMixStage> Stages;
			Stages.Emplace(Bus, FMath::Clamp(Volume * 0.01f, 0.0f, 1.0f));
			UAudioModulationStatics::UpdateMix(this, Mix, MoveTemp(Stages), 0.0f);
		}
	}
}

void UUserSettingsManager::OnResolutionDialogClosed(int32 ButtonIndex)
{
	if (!OldResolution.IsSet())
	{
		return;
	}

	const FResolutionOption Previous = OldResolution.GetValue();
	OldResolution.Reset();
	if (ButtonIndex == 1)
	{
		ConfirmVideoMode();
	}
	else
	{
		SetScreenResolution(Previous.Key);
		SetFullscreenMode(Previous.Value);

		ConfirmVideoMode();
		ApplyResolutionSettings(false);
		RequestUIUpdate();
	}
}

#undef LOCTEXT_NAMESPACE
