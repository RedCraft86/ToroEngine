// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserSettings/UserSettingTags.h"

namespace UserSettingTags
{
	UE_DEFINE_GAMEPLAY_TAG(Base, "UserSetting");

	// Camera
	UE_DEFINE_GAMEPLAY_TAG(Camera, "UserSetting.Camera");
	UE_DEFINE_GAMEPLAY_TAG(Camera_SensitivityX, "UserSetting.Camera.SensitivityX");
	UE_DEFINE_GAMEPLAY_TAG(Camera_SensitivityY, "UserSetting.Camera.SensitivityY");
	UE_DEFINE_GAMEPLAY_TAG(Camera_InvertMouseX, "UserSetting.Camera.InvertMouseX");
	UE_DEFINE_GAMEPLAY_TAG(Camera_InvertMouseY, "UserSetting.Camera.InvertMouseY");
	UE_DEFINE_GAMEPLAY_TAG(Camera_SmoothTurning, "UserSetting.Camera.SmoothTurning");

	// Display
	UE_DEFINE_GAMEPLAY_TAG(Display, "UserSetting.Display");
	UE_DEFINE_GAMEPLAY_TAG(Display_Resolution, "UserSetting.Display.Resolution");
	UE_DEFINE_GAMEPLAY_TAG(Display_VSync, "UserSetting.Display.VSync");
	UE_DEFINE_GAMEPLAY_TAG(Display_FrameRateLimit, "UserSetting.Display.FrameRateLimit");
	UE_DEFINE_GAMEPLAY_TAG(Display_Brightness, "UserSetting.Display.Brightness");

	// Graphics
	UE_DEFINE_GAMEPLAY_TAG(Graphics, "UserSetting.Graphics");

	// Graphics: Image Fidelity
	UE_DEFINE_GAMEPLAY_TAG(Graphics_ImageFidelityMode, "UserSetting.Graphics.ImageFidelityMode");
	UE_DEFINE_GAMEPLAY_TAG(Graphics_ResolutionScale, "UserSetting.Graphics.ResolutionScale");
	UE_DEFINE_GAMEPLAY_TAG(Graphics_TSRPercentage, "UserSetting.Graphics.TSRPercentage");

	// Graphics: Effects
	UE_DEFINE_GAMEPLAY_TAG(Graphics_MotionBlurAmount, "UserSetting.Graphics.MotionBlurAmount");
	UE_DEFINE_GAMEPLAY_TAG(Graphics_LumenActiveMode, "UserSetting.Graphics.LumenActiveMode");
	UE_DEFINE_GAMEPLAY_TAG(Graphics_LumenRayLightingMode, "UserSetting.Graphics.LumenRayLightingMode");

	// Graphics: Scalability
	UE_DEFINE_GAMEPLAY_TAG(Graphics_AutoDetectScalability, "UserSetting.Graphics.AutoDetectScalability");
	UE_DEFINE_GAMEPLAY_TAG(Graphics_OverallQuality, "UserSetting.Graphics.OverallQuality");
	UE_DEFINE_GAMEPLAY_TAG(Graphics_ViewDistanceQuality, "UserSetting.Graphics.ViewDistanceQuality");
	UE_DEFINE_GAMEPLAY_TAG(Graphics_AntiAliasingQuality, "UserSetting.Graphics.AntiAliasingQuality");
	UE_DEFINE_GAMEPLAY_TAG(Graphics_ShadowQuality, "UserSetting.Graphics.ShadowQuality");
	UE_DEFINE_GAMEPLAY_TAG(Graphics_GlobalIlluminationQuality, "UserSetting.Graphics.GlobalIlluminationQuality");
	UE_DEFINE_GAMEPLAY_TAG(Graphics_ReflectionQuality, "UserSetting.Graphics.ReflectionQuality");
	UE_DEFINE_GAMEPLAY_TAG(Graphics_PostProcessQuality, "UserSetting.Graphics.PostProcessQuality");
	UE_DEFINE_GAMEPLAY_TAG(Graphics_TextureQuality, "UserSetting.Graphics.TextureQuality");
	UE_DEFINE_GAMEPLAY_TAG(Graphics_EffectsQuality, "UserSetting.Graphics.EffectsQuality");
	UE_DEFINE_GAMEPLAY_TAG(Graphics_FoliageQuality, "UserSetting.Graphics.FoliageQuality");
	UE_DEFINE_GAMEPLAY_TAG(Graphics_ShadingQuality, "UserSetting.Graphics.ShadingQuality");
	UE_DEFINE_GAMEPLAY_TAG(Graphics_LandscapeQuality, "UserSetting.Graphics.LandscapeQuality");

	// Audio
	UE_DEFINE_GAMEPLAY_TAG(Audio, "UserSetting.Audio");
	UE_DEFINE_GAMEPLAY_TAG(Audio_MasterVolume, "UserSetting.Audio.MasterVolume");
	UE_DEFINE_GAMEPLAY_TAG(Audio_UIVolume, "UserSetting.Audio.UIVolume");
	UE_DEFINE_GAMEPLAY_TAG(Audio_MusicVolume, "UserSetting.Audio.MusicVolume");
	UE_DEFINE_GAMEPLAY_TAG(Audio_EffectsVolume, "UserSetting.Audio.EffectsVolume");
	UE_DEFINE_GAMEPLAY_TAG(Audio_DialogueVolume, "UserSetting.Audio.DialogueVolume");

	// Developer
	UE_DEFINE_GAMEPLAY_TAG(Developer, "UserSetting.Developer");
}
