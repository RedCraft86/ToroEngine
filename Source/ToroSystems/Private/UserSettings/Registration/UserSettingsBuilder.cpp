// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserSettings/Registration/UserSettingsBuilder.h"
#include "UserSettings/Registration/UserSettingsRegistry.h"
#include "UserSettings/UserSettingsManager.h"
#include "UserSettings/UserSettingsConfig.h"
#include "UserSettings/UserSettingTags.h"
#include "Libraries/ToroCVarLibrary.h"
#include "HAL/IConsoleManager.h"

#define LOCTEXT_NAMESPACE "UserSettings"

void UUserSettingsBuilder::Build(FUserSettingsRegistry& Registry, UUserSettingsManager* Settings)
{
	Registry.Reset();
	UUserSettingsManager* SettingManager = Settings;
	if (!SettingManager)
	{
		SettingManager = UUserSettingsManager::Get();
	}
	if (!SettingManager)
	{
		return;
	}

	const TSubclassOf<UUserSettingsBuilder> Builder = UUserSettingsConfig::Get().SettingsBuilder.LoadSynchronous();
	if (const UUserSettingsBuilder* CDO = Builder ? Builder->GetDefaultObject<UUserSettingsBuilder>() : nullptr)
	{
		CDO->BuildRegistry(Registry, *SettingManager);
	}
}

void UUserSettingsBuilder::BuildRegistry(FUserSettingsRegistry& Registry, UUserSettingsManager& Settings) const
{
	using namespace UserSettingTags;

	const TWeakObjectPtr<UUserSettingsManager> WeakSettings(&Settings);

	FUserSettingPage& GeneralPage = Registry.EditPage(Camera.GetTag(), LOCTEXT("General", "General"))
		.Description(LOCTEXT("GeneralPageDescription", "Adjust general user preferences for the game."))
		.Impact(EUserSettingImpact::None);

	// General: Camera
	{
		FUserSettingSection& CameraControls = GeneralPage.EditSection(TEXT("CameraControls"), LOCTEXT("CameraControls", "Camera Controls"))
		   .Description(LOCTEXT("CameraControlsDescription", "Fine-tune how the camera responds to mouse input."))
		   .Impact(EUserSettingImpact::None);

		CameraControls.AddSlider(Camera_SensitivityX.GetTag())
			.DisplayName(LOCTEXT("Camera_SensitivityX", "Horizontal Sensitivity"))
			.Description(LOCTEXT("Camera_SensitivityXDescription", "Adjusts how far the camera turns with horizontal mouse movement."))
			.Impact(EUserSettingImpact::None)
			.Range(0.2f, 5.0f)
			.Step(0.1f)
			.NumDecimals(1)
			.Default(1.0f)
			.Bind(&Settings,
				&UUserSettingsManager::GetSensitivityX,
				&UUserSettingsManager::SetSensitivityX
			);

		CameraControls.AddSlider(Camera_SensitivityY.GetTag())
			.DisplayName(LOCTEXT("Camera_SensitivityY", "Vertical Sensitivity"))
			.Description(LOCTEXT("Camera_SensitivityYDescription", "Adjusts how far the camera tilts with vertical mouse movement."))
			.Impact(EUserSettingImpact::None)
			.Range(0.2f, 5.0f)
			.Step(0.1f)
			.NumDecimals(1)
			.Default(1.0f)
			.Bind(&Settings,
				&UUserSettingsManager::GetSensitivityY,
				&UUserSettingsManager::SetSensitivityY
			);

		CameraControls.AddPicker<bool>(Camera_InvertMouseX.GetTag())
			.DisplayName(LOCTEXT("Camera_InvertMouseX", "Invert Mouse X"))
			.Description(LOCTEXT("Camera_InvertMouseXDescription", "Reverses horizontal mouse look."))
			.Impact(EUserSettingImpact::None)
			.Option(false, LOCTEXT("Off", "Off"))
			.Option(true, LOCTEXT("On", "On"))
			.Default(false)
			.Bind(&Settings,
				&UUserSettingsManager::GetInvertMouseX,
				&UUserSettingsManager::SetInvertMouseX
			);

		CameraControls.AddPicker<bool>(Camera_InvertMouseY.GetTag())
			.DisplayName(LOCTEXT("Camera_InvertMouseY", "Invert Mouse Y"))
			.Description(LOCTEXT("Camera_InvertMouseYDescription", "Reverses vertical mouse look."))
			.Impact(EUserSettingImpact::None)
			.Option(false, LOCTEXT("Off", "Off"))
			.Option(true, LOCTEXT("On", "On"))
			.Default(false)
			.Bind(&Settings,
				&UUserSettingsManager::GetInvertMouseY,
				&UUserSettingsManager::SetInvertMouseY
			);

		CameraControls.AddSlider(Camera_SmoothTurning.GetTag())
			.DisplayName(LOCTEXT("Camera_SmoothTurning", "Smooth Turning"))
			.Description(LOCTEXT("Camera_SmoothTurningDescription", "Smooths changes in camera rotation."))
			.Impact(EUserSettingImpact::None)
			.Range(0.0f, 1.0f)
			.Step(0.05f)
			.NumDecimals(2)
			.Default(1.0f)
			.Bind(&Settings,
				&UUserSettingsManager::GetSmoothTurning,
				&UUserSettingsManager::SetSmoothTurning
			);
	}

	FUserSettingPage& DisplayPage = Registry.EditPage(Display.GetTag(), LOCTEXT("Display", "Display"))
		.Description(LOCTEXT("DisplayPageDescription", "Choose your display mode, frame rate limit, and brightness."))
		.Impact(EUserSettingImpact::High);
	// Display
	{
		FUserSettingSection& Screen = DisplayPage.EditSection(TEXT("Screen"), LOCTEXT("DisplayScreen", "Screen"))
			.Description(LOCTEXT("ScreenDescription", "Set the resolution, window mode, VSync, frame rate limit, and brightness."))
			.Impact(EUserSettingImpact::High);

		Screen.AddPicker<UUserSettingsManager::FResolutionOption>(Display_Resolution.GetTag())
			.DisplayName(LOCTEXT("Display_Resolution", "Resolution"))
			.Description(LOCTEXT("Display_ResolutionDescription", "Sets the screen resolution and window mode. Higher resolutions can reduce frame rate."))
			.Impact(EUserSettingImpact::High)
			.FromArray(Settings.GenerateResolutionOptions(), [](const UUserSettingsManager::FResolutionOption& Option)
			{
				FText Mode = LOCTEXT("Windowed", "Windowed");
				if (Option.Value == EWindowMode::Fullscreen)
				{
					Mode = LOCTEXT("Fullscreen", "Fullscreen");
				}
				else if (Option.Value == EWindowMode::WindowedFullscreen)
				{
					Mode = LOCTEXT("Borderless", "Borderless");
				}

				return FText::Format(LOCTEXT("ResolutionFormat", "{0} x {1} ({2})"),
					FText::AsNumber(Option.Key.X, &FNumberFormattingOptions::DefaultNoGrouping()),
					FText::AsNumber(Option.Key.Y, &FNumberFormattingOptions::DefaultNoGrouping()), Mode
				);
			})
			.Bind(&Settings,
				&UUserSettingsManager::GetResolutionOption,
				&UUserSettingsManager::SetResolutionOption
			);

		Screen.AddPicker<bool>(Display_VSync.GetTag())
			.DisplayName(LOCTEXT("Display_VSync", "VSync"))
			.Description(LOCTEXT("Display_VSyncDescription", "Synchronizes frames with the display to reduce tearing, which can increase input latency."))
			.Impact(EUserSettingImpact::Medium)
			.Option(false, LOCTEXT("Off", "Off"))
			.Option(true, LOCTEXT("On", "On"))
			.Default(true)
			.Bind(&Settings,
				&UUserSettingsManager::IsVSyncEnabled,
				&UUserSettingsManager::SetVSyncEnabled
			);

		Screen.AddPicker<float>(Display_FrameRateLimit.GetTag())
			.DisplayName(LOCTEXT("Display_FrameRateLimit", "Frame Rate Limit"))
			.Description(LOCTEXT("Display_FrameRateLimitDescription", "Caps the frame rate. Choose Unlimited to remove the cap."))
			.Impact(EUserSettingImpact::Medium)
			.FromArray({
				30.0f,
				60.0f,
				120.0f,
				0.0f
			}, [](const float& Limit)
			{
				return Limit == 0.0f 
					? LOCTEXT("Unlimited", "Unlimited")
					: FText::Format(LOCTEXT("FrameRateFormat", "{0} FPS"), FText::AsNumber(Limit));
			})
			.Default(60.0f)
			.Bind(&Settings,
				&UUserSettingsManager::GetFrameRateLimit,
				&UUserSettingsManager::SetFrameRateLimit
			);

		Screen.AddSlider(Display_Brightness.GetTag())
			.DisplayName(LOCTEXT("Display_Brightness", "Brightness (%)"))
			.Description(LOCTEXT("Display_BrightnessDescription", "Adjusts the brightness of midtones."))
			.Impact(EUserSettingImpact::None)
			.Range(20.0f, 80.0f)
			.Step(1.0f)
			.NumDecimals(0)
			.Default(50.0f)
			.Bind(&Settings,
				&UUserSettingsManager::GetBrightness,
				&UUserSettingsManager::SetBrightness
			);
	}

	FUserSettingPage& GraphicsPage = Registry.EditPage(Graphics.GetTag(), LOCTEXT("Graphics", "Graphics"))
		.Description(LOCTEXT("GraphicsPageDescription", "Balance image quality and rendering performance."))
		.Impact(EUserSettingImpact::High);

	// Graphics: Image Fidelity
	{
		FUserSettingSection& ImageFidelity = GraphicsPage.EditSection(TEXT("ImageFidelity"), LOCTEXT("GraphicsImageFidelity", "Image Fidelity"))
			.Description(LOCTEXT("ImageFidelityDescription", "Choose anti-aliasing and set the internal rendering resolution."))
			.Impact(EUserSettingImpact::High);

		ImageFidelity.AddPicker<EImageFidelityMode::Type>(Graphics_ImageFidelityMode.GetTag())
			.DisplayName(LOCTEXT("Graphics_ImageFidelityMode", "Anti-Aliasing"))
			.Description(LOCTEXT("Graphics_ImageFidelityModeDescription", "Chooses how the game smooths jagged edges and reconstructs the image."))
			.Impact(EUserSettingImpact::Medium)
			.FromArray({
				EImageFidelityMode::None,
				EImageFidelityMode::FXAA,
				EImageFidelityMode::TAA,
				EImageFidelityMode::TSR,
				EImageFidelityMode::SMAA
			}, EImageFidelityMode::ToDisplayText)
			.Default(EImageFidelityMode::TAA)
			.Bind(&Settings,
				&UUserSettingsManager::GetImageFidelityMode,
				&UUserSettingsManager::SetImageFidelityMode
			);

		ImageFidelity.AddSlider(Graphics_ResolutionScale.GetTag())
			.DisplayName(LOCTEXT("Graphics_ResolutionScale", "Resolution Scale (%)"))
			.Description(LOCTEXT("Graphics_ResolutionScaleDescription", "Sets the internal rendering resolution. Lower percentages can improve performance at the cost of sharpness."))
			.Impact(EUserSettingImpact::High)
			.Type(EUserSettingSliderType::Live)
			.Range(1.0f, 100.0f)
			.Step(1.0f)
			.NumDecimals(0)
			.Default(100.0f)
			.IsEnabled([WeakSettings]
			{
				if (const UUserSettingsManager* Manager = WeakSettings.Get())
				{
					return Manager->GetImageFidelityMode() == EImageFidelityMode::None
						|| Manager->GetImageFidelityMode() == EImageFidelityMode::FXAA
						|| Manager->GetImageFidelityMode() == EImageFidelityMode::TAA
						|| Manager->GetImageFidelityMode() == EImageFidelityMode::SMAA;
				}

				return false;
			})
			.BindCallbacks(&Settings,
				[](const UUserSettingsManager& Manager, const FUserSettingEntry&)
				{
					float Normalized, Value, Min, Max;
					Manager.GetResolutionScaleInformationEx(Normalized, Value, Min, Max);
					return Normalized * 100.0f;
				},
				[](UUserSettingsManager& Manager, const FUserSettingEntry&, const float& Value)
				{
					Manager.SetResolutionScaleNormalized(Value * 0.01f);
				}
			)
			.BindPostWrite(&Settings,
				[](const UUserSettingsManager& Manager, const FUserSettingEntry&)
				{
					Manager.ApplyFidelitySettings();
				}
			);

		ImageFidelity.AddSlider(Graphics_TSRPercentage.GetTag())
			.DisplayName(LOCTEXT("Graphics_TSRPercentage", "TSR Render Percentage (%)"))
			.Description(LOCTEXT("Graphics_TSRPercentageDescription", "Sets the input resolution for Temporal Super Resolution. Lower percentages reduce rendering cost."))
			.Impact(EUserSettingImpact::High)
			.Range(10.0f, 200.0f)
			.Step(1.0f)
			.NumDecimals(0)
			.Default(100.0f)
			.IsEnabled([WeakSettings]
			{
				const UUserSettingsManager* Manager = WeakSettings.Get();
				return Manager && Manager->GetImageFidelityMode() == EImageFidelityMode::TSR;
			})
			.Bind(&Settings,
				&UUserSettingsManager::GetTSRPercentage,
				&UUserSettingsManager::SetTSRPercentage
			);
	}

	// Graphics: Effects
	{
		FUserSettingSection& Effects = GraphicsPage.EditSection(TEXT("Effects"), LOCTEXT("GraphicsEffects", "Effects"))
			.Description(LOCTEXT("EffectsDescription", "Adjust motion blur, Lumen lighting, and reflections."))
			.Impact(EUserSettingImpact::High);

		Effects.AddPicker<int32>(Graphics_MotionBlurAmount.GetTag())
			.DisplayName(LOCTEXT("Graphics_MotionBlurAmount", "Motion Blur"))
			.Description(LOCTEXT("Graphics_MotionBlurAmountDescription", "Controls the amount of blur during motion."))
			.Impact(EUserSettingImpact::Low)
			.Option(0, LOCTEXT("Off", "Off"))
			.Option(1, LOCTEXT("Low", "Low"))
			.Option(2, LOCTEXT("Medium", "Medium"))
			.Option(3, LOCTEXT("High", "High"))
			.Default(1)
			.Bind(&Settings,
				&UUserSettingsManager::GetMotionBlurAmount,
				&UUserSettingsManager::SetMotionBlurAmount
			);

		Effects.AddPicker<ELumenActiveMode::Type>(Graphics_LumenActiveMode.GetTag())
			.DisplayName(LOCTEXT("Graphics_LumenActiveMode", "Lumen"))
			.Description(LOCTEXT("Graphics_LumenActiveModeDescription", "Controls whether Lumen provides indirect lighting, reflections, or both."))
			.Impact(EUserSettingImpact::High)
			.FromArray({
				ELumenActiveMode::Disabled,
				ELumenActiveMode::Lighting,
				ELumenActiveMode::Reflections,
				ELumenActiveMode::Enabled
			}, ELumenActiveMode::ToDisplayText)
			.Default(ELumenActiveMode::Enabled)
			.Bind(&Settings,
				&UUserSettingsManager::GetLumenActiveMode,
				&UUserSettingsManager::SetLumenActiveMode
			);

		Effects.AddPicker<ELumenRayLightingMode::Type>(Graphics_LumenRayLightingMode.GetTag())
			.DisplayName(LOCTEXT("Graphics_LumenRayLightingMode", "Lumen Ray Lighting"))
			.Description(LOCTEXT("Graphics_LumenRayLightingModeDescription", "Chooses how Lumen computes lighting at ray hits. Hit lighting adds detail at a higher rendering cost."))
			.Impact(EUserSettingImpact::High)
			.FromArray({
				ELumenRayLightingMode::SurfaceCache,
				ELumenRayLightingMode::HitLighting,
				ELumenRayLightingMode::HitReflectionsOnly
			}, ELumenRayLightingMode::ToDisplayText)
			.Default(ELumenRayLightingMode::SurfaceCache)
			.IsEnabled([WeakSettings]
			{
				const UUserSettingsManager* Manager = WeakSettings.Get();
				return Manager && Manager->GetLumenActiveMode() != ELumenActiveMode::Disabled;
			})
			.Bind(&Settings,
				&UUserSettingsManager::GetLumenRayLightingMode,
				&UUserSettingsManager::SetLumenRayLightingMode
			);
	}

	// Graphics: Scalability
	{
		FUserSettingSection& Quality = GraphicsPage.EditSection(TEXT("Quality"), LOCTEXT("GraphicsQuality", "Scalability"))
		   .Description(LOCTEXT("QualityDescription", "Detect recommended quality settings or tune individual graphics features."))
		   .Impact(EUserSettingImpact::High);

		Quality.AddAction(Graphics_AutoDetectScalability.GetTag())
			.DisplayName(LOCTEXT("Graphics_AutoDetectScalability", "Auto-Detect Quality"))
			.Description(LOCTEXT("Graphics_AutoDetectScalabilityDescription", "Runs a hardware benchmark to choose graphics quality settings."))
			.Impact(EUserSettingImpact::High)
			.BindCallback(&Settings,
				[](UUserSettingsManager& Manager, const FUserSettingEntry&)
				{
					Manager.RunHardwareBenchmark();
				}
			);

		Quality.AddPicker<int32>(Graphics_OverallQuality.GetTag())
			.DisplayName(LOCTEXT("Graphics_OverallQuality", "Overall Quality"))
			.Description(LOCTEXT("Graphics_OverallQualityDescription", "Applies a preset to the graphics quality groups together."))
			.Impact(EUserSettingImpact::High)
			.FromArray({
				EUserScalabilityValue::Low,
				EUserScalabilityValue::Medium,
				EUserScalabilityValue::High,
				EUserScalabilityValue::Epic,
				EUserScalabilityValue::Cinematic,
				EUserScalabilityValue::Custom
			}, EUserScalabilityValue::ToDisplayText)
			.BindCallbacks(&Settings,
				[](const UUserSettingsManager& Manager, const FUserSettingEntry&) -> int32
				{
					const int32 Level = Manager.GetOverallScalabilityLevel();
					return Level == INDEX_NONE ? EUserScalabilityValue::Custom : Level;
				},
				[](UUserSettingsManager& Manager, const FUserSettingEntry&, const int32& Level)
				{
					Manager.SetOverallScalabilityLevel(Level);
				}
			)
			.IsDefault([WeakSettings]
			{
				const UUserSettingsManager* Manager = WeakSettings.Get();
				return Manager && Manager->IsAtScalabilityBaseline();
			})
			.BindReset(&Settings,
				[](UUserSettingsManager& Manager, const FUserSettingEntry&)
				{
					Manager.RevertAllScalabilitySettings();
				}
			);

		const auto AddQuality = [&Quality, &Settings, WeakSettings](const FGameplayTag& Tag, const FText& Label,
			const FText& Description, EUserSettingImpact::Type Impact, auto Getter, auto Setter,
			int32 Scalability::FQualityLevels::* BaselineField
		)
		{
			Quality.AddPicker<int32>(Tag)
				.DisplayName(Label)
				.Description(Description)
				.Impact(Impact)
				.FromArray({
					EUserScalabilityValue::Low,
					EUserScalabilityValue::Medium,
					EUserScalabilityValue::High,
					EUserScalabilityValue::Epic,
					EUserScalabilityValue::Cinematic
				}, EUserScalabilityValue::ToDisplayText)
				.Bind(&Settings,
					Getter,
					Setter
				)
				.IsDefault([WeakSettings, Getter, BaselineField]
				{
					const UUserSettingsManager* Manager = WeakSettings.Get();
					return Manager && (Manager->*Getter)() == Manager->GetScalabilityBaseline().*BaselineField;
				})
				.BindReset(&Settings,
					[Setter, BaselineField](UUserSettingsManager& Manager, const FUserSettingEntry&)
					{
						(Manager.*Setter)(Manager.GetScalabilityBaseline().*BaselineField);
					}
				);
		};

		AddQuality(Graphics_ViewDistanceQuality.GetTag(),
			LOCTEXT("Graphics_ViewDistanceQuality", "View Distance"),
			LOCTEXT("Graphics_ViewDistanceQualityDescription", "Controls how far away scene objects remain visible."),
			EUserSettingImpact::High,
			&UUserSettingsManager::GetViewDistanceQuality,
			&UUserSettingsManager::SetViewDistanceQuality,
			&Scalability::FQualityLevels::ViewDistanceQuality
		);

		AddQuality(Graphics_AntiAliasingQuality.GetTag(),
			LOCTEXT("Graphics_AntiAliasingQuality", "Anti-Aliasing Quality"),
			LOCTEXT("Graphics_AntiAliasingQualityDescription", "Adjusts the quality of the active anti-aliasing method."),
			EUserSettingImpact::Medium,
			&UUserSettingsManager::GetAntiAliasingQuality,
			&UUserSettingsManager::SetAntiAliasingQuality,
			&Scalability::FQualityLevels::AntiAliasingQuality
		);

		AddQuality(Graphics_ShadowQuality.GetTag(),
			LOCTEXT("Graphics_ShadowQuality", "Shadows"),
			LOCTEXT("Graphics_ShadowQualityDescription", "Controls the detail and distance of rendered shadows."),
			EUserSettingImpact::High,
			&UUserSettingsManager::GetShadowQuality,
			&UUserSettingsManager::SetShadowQuality,
			&Scalability::FQualityLevels::ShadowQuality
		);

		AddQuality(Graphics_GlobalIlluminationQuality.GetTag(),
			LOCTEXT("Graphics_GlobalIlluminationQuality", "Global Illumination"),
			LOCTEXT("Graphics_GlobalIlluminationQualityDescription", "Adjusts the quality of indirect lighting."),
			EUserSettingImpact::High,
			&UUserSettingsManager::GetGlobalIlluminationQuality,
			&UUserSettingsManager::SetGlobalIlluminationQuality,
			&Scalability::FQualityLevels::GlobalIlluminationQuality
		);

		AddQuality(Graphics_ReflectionQuality.GetTag(),
			LOCTEXT("Graphics_ReflectionQuality", "Reflections"),
			LOCTEXT("Graphics_ReflectionQualityDescription", "Adjusts the quality of rendered reflections."),
			EUserSettingImpact::High,
			&UUserSettingsManager::GetReflectionQuality,
			&UUserSettingsManager::SetReflectionQuality,
			&Scalability::FQualityLevels::ReflectionQuality
		);

		AddQuality(Graphics_PostProcessQuality.GetTag(),
			LOCTEXT("Graphics_PostProcessQuality", "Post Processing"),
			LOCTEXT("Graphics_PostProcessQualityDescription", "Adjusts the quality of effects applied after scene rendering."),
			EUserSettingImpact::Medium,
			&UUserSettingsManager::GetPostProcessingQuality,
			&UUserSettingsManager::SetPostProcessingQuality,
			&Scalability::FQualityLevels::PostProcessQuality
		);

		AddQuality(Graphics_TextureQuality.GetTag(),
			LOCTEXT("Graphics_TextureQuality", "Textures"),
			LOCTEXT("Graphics_TextureQualityDescription", "Controls texture detail and graphics memory usage."),
			EUserSettingImpact::Medium,
			&UUserSettingsManager::GetTextureQuality,
			&UUserSettingsManager::SetTextureQuality,
			&Scalability::FQualityLevels::TextureQuality
		);

		AddQuality(Graphics_EffectsQuality.GetTag(),
			LOCTEXT("Graphics_EffectsQuality", "Effects"),
			LOCTEXT("Graphics_EffectsQualityDescription", "Adjusts the quality of visual effects such as particles."),
			EUserSettingImpact::Medium,
			&UUserSettingsManager::GetVisualEffectQuality,
			&UUserSettingsManager::SetVisualEffectQuality,
			&Scalability::FQualityLevels::EffectsQuality
		);

		AddQuality(Graphics_FoliageQuality.GetTag(),
			LOCTEXT("Graphics_FoliageQuality", "Foliage"),
			LOCTEXT("Graphics_FoliageQualityDescription", "Adjusts the density and detail of rendered vegetation."),
			EUserSettingImpact::High,
			&UUserSettingsManager::GetFoliageQuality,
			&UUserSettingsManager::SetFoliageQuality,
			&Scalability::FQualityLevels::FoliageQuality
		);

		AddQuality(Graphics_ShadingQuality.GetTag(),
			LOCTEXT("Graphics_ShadingQuality", "Shading"),
			LOCTEXT("Graphics_ShadingQualityDescription", "Adjusts the quality of surface shading."),
			EUserSettingImpact::Medium,
			&UUserSettingsManager::GetShadingQuality,
			&UUserSettingsManager::SetShadingQuality,
			&Scalability::FQualityLevels::ShadingQuality
		);

		AddQuality(Graphics_LandscapeQuality.GetTag(),
			LOCTEXT("Graphics_LandscapeQuality", "Landscape"),
			LOCTEXT("Graphics_LandscapeQualityDescription", "Adjusts the rendering detail of terrain."),
			EUserSettingImpact::Medium,
			&UUserSettingsManager::GetLandscapeQuality,
			&UUserSettingsManager::SetLandscapeQuality,
			&Scalability::FQualityLevels::LandscapeQuality
		);
	}

	FUserSettingPage& AudioPage = Registry.EditPage(UserSettingTags::Audio.GetTag(), LOCTEXT("Audio", "Audio"))
		.Description(LOCTEXT("AudioPageDescription", "Adjust the overall volume and the balance between audio channels."))
		.Impact(EUserSettingImpact::None);
	// Audio
	{
		FUserSettingSection& Volume = AudioPage.EditSection(TEXT("Volume"), LOCTEXT("AudioVolume", "Volume"))
			.Description(LOCTEXT("VolumeDescription", "Set the volume for the interface, music, effects, and dialogue."))
			.Impact(EUserSettingImpact::None);

		const auto AddVolume = [&Volume, &Settings](const FGameplayTag& Tag, const FText& Label, const FText& Desc)
		{
			Volume.AddSlider(Tag)
				.DisplayName(Label)
				.Description(Desc)
				.Impact(EUserSettingImpact::None)
				.Range(0.0f, 100.0f)
				.Step(1.0f)
				.NumDecimals(0)
				.Default(100.0f)
				.BindCallbacks(&Settings,
					[Tag](const UUserSettingsManager& Manager, const FUserSettingEntry&)
					{
						return Manager.GetAudioVolume(Tag);
					},
					[Tag](UUserSettingsManager& Manager, const FUserSettingEntry&, const float& Value)
					{
						Manager.SetAudioVolume(Tag, Value);
					}
				);
		};

		AddVolume(Audio_MasterVolume.GetTag(),
			LOCTEXT("Audio_MasterVolume", "Master (%)"),
			LOCTEXT("Audio_MasterVolumeDescription", "Adjusts the overall volume of game audio.")
		);

		AddVolume(Audio_UIVolume.GetTag(),
			LOCTEXT("Audio_UIVolume", "User Interface (%)"),
			LOCTEXT("Audio_UIVolumeDescription", "Adjusts the volume of interface sounds.")
		);

		AddVolume(Audio_MusicVolume.GetTag(),
			LOCTEXT("Audio_MusicVolume", "Music (%)"),
			LOCTEXT("Audio_MusicVolumeDescription", "Adjusts the volume of music.")
		);

		AddVolume(Audio_EffectsVolume.GetTag(),
			LOCTEXT("Audio_EffectsVolume", "Effects (%)"),
			LOCTEXT("Audio_EffectsVolumeDescription", "Adjusts the volume of sound effects.")
		);

		AddVolume(Audio_DialogueVolume.GetTag(),
			LOCTEXT("Audio_DialogueVolume", "Dialogue (%)"),
			LOCTEXT("Audio_DialogueVolumeDescription", "Adjusts the volume of spoken dialogue.")
		);
	}

	FUserSettingPage& DeveloperPage = Registry.EditPage(TEXT("Developer"), LOCTEXT("Developer", "Developer"))
		.Description(LOCTEXT("DeveloperPageDescription", "Adjust debug flags for the current session."))
		.Impact(EUserSettingImpact::None);

	// Developer: Debug Flags
	{
		FUserSettingSection& DebugFlags = DeveloperPage.EditSection(TEXT("DebugFlags"), LOCTEXT("DebugFlags", "Debug Flags"))
		   .Description(LOCTEXT("DebugFlagsDescription", "Changes take effect immediately and are not saved."))
		   .Impact(EUserSettingImpact::None);

		const auto AddDebugFlag = [&DebugFlags, &Settings](const FString& Flag)
		{
			FText Description = LOCTEXT("DebugFlagDefaultDescription", "Flag that toggles something... or nothing");
			if (const IConsoleVariable* CVar = UToroCVarLibrary::FindCVar(Flag))
			{
				Description = FText::FromString(CVar->GetHelp());
			}

			DebugFlags.AddPicker<bool>(FName(*Flag))
				.DisplayName(FText::FromString(Flag))
				.Description(Description)
				.Impact(EUserSettingImpact::None)
				.Option(false, LOCTEXT("DebugFlagOff", "Off"))
				.Option(true, LOCTEXT("DebugFlagOn", "On"))
				.IsEnabled([Flag]
				{
					return UToroCVarLibrary::FindCVar(Flag) != nullptr;
				})
				.BindCallbacks(&Settings,
					[Flag](const UUserSettingsManager&, const FUserSettingEntry&)
					{
						return UToroCVarLibrary::GetCVarBool(Flag);
					},
					[Flag](UUserSettingsManager&, const FUserSettingEntry&, const bool& bEnabled)
					{
						UToroCVarLibrary::SetCVarBool(Flag, bEnabled);
					}
				);
		};

		AddDebugFlag(UserSettingFlags::ShowFrameRate);
		AddDebugFlag(UserSettingFlags::ShowInvisibleWalls);
	}
}

#undef LOCTEXT_NAMESPACE
