// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserSettings/UserSettingsConfig.h"
#include "UserSettings/UserSettingTags.h"
#include "UserSettings/Registration/UserSettingsBuilder.h"

#define NATIVE_AUDIO_CHANNEL(Channel, Path) \
	AudioChannels.Add(UserSettingTags::Channel.GetTag()) = FSoftObjectPath(TEXT(Path))

UUserSettingsConfig::UUserSettingsConfig()
{
	SettingsBuilder = UUserSettingsBuilder::StaticClass();
	AudioMix = FSoftObjectPath(TEXT("/ToroEngine/Audio/CBM_ToroEngine.CBM_ToroEngine"));
	NATIVE_AUDIO_CHANNEL(Audio_MasterVolume, "/ToroEngine/Audio/Control/CB_Volume_Master.CB_Volume_Master");
	NATIVE_AUDIO_CHANNEL(Audio_MusicVolume, "/ToroEngine/Audio/Control/CB_Volume_Music.CB_Volume_Music");
	NATIVE_AUDIO_CHANNEL(Audio_EffectsVolume, "/ToroEngine/Audio/Control/CB_Volume_Effects.CB_Volume_Effects");
	NATIVE_AUDIO_CHANNEL(Audio_DialogueVolume, "/ToroEngine/Audio/Control/CB_Volume_Dialogue.CB_Volume_Dialogue");
	NATIVE_AUDIO_CHANNEL(Audio_UIVolume, "/ToroEngine/Audio/Control/CB_Volume_UserInterface.CB_Volume_UserInterface");
}
#undef NATIVE_AUDIO_CHANNEL

USoundControlBus* UUserSettingsConfig::GetAudioChannel(const FGameplayTag& InChannel) const
{
	const TSoftObjectPtr<USoundControlBus>* SC = AudioChannels.Find(InChannel);
	return (SC && !SC->IsNull()) ? SC->LoadSynchronous() : nullptr;
}
