// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Misc/Optional.h"
#include "Templates/SubclassOf.h"
#include "UObject/WeakObjectPtrTemplates.h"
#include "UserSettings/UserSettingTypes.h"
#include "GameFramework/GameUserSettings.h"
#include "UserSettingsManager.generated.h"

class AToroWorldSettings;

/**
 * Stores Toro's camera, display, graphics, and audio preferences.
 * Settings that preview changes immediately are marked below. Use ApplySettings to apply and save the full set.
 */
UCLASS(Config = GameUserSettings, ConfigDoNotCheckDefaults, Blueprintable, BlueprintType)
class TOROSYSTEMS_API UUserSettingsManager : public UGameUserSettings
{
	GENERATED_BODY()

public:

	/** A display size in pixels paired with its window mode. */
	using FResolutionOption = TPair<FIntPoint, EWindowMode::Type>;

	UUserSettingsManager();

	/**
	 * Returns the active Toro game user settings, or nullptr if no matching instance is available.
	 * @param Class Optional subclass filter. Leave unset to accept any Toro game user settings.
	 */
	UFUNCTION(BlueprintPure, Category = ToroEngine,
		meta = (DisplayName = "Get User Settings Manager", DeterminesOutputType = Class))
	[[nodiscard]] static UUserSettingsManager* GetUserSettingsManagerByClass(TSubclassOf<UUserSettingsManager> Class);

	/** Returns the active game user settings as T, or nullptr if no compatible instance is available. */
	template <typename T = UUserSettingsManager>
	[[nodiscard]] static T* Get()
	{
		static_assert(TIsDerivedFrom<T, UUserSettingsManager>::Value,
			"T must derive from UToroGameUserSettings");
		return Cast<T>(GetUserSettingsManagerByClass(T::StaticClass()));
	}

	/** Restores benchmark quality levels while preserving resolution scale. Apply settings to use the restored values. */
	void RevertAllScalabilitySettings();

	/** Returns whether the current quality groups match the saved baseline, ignoring resolution scale. */
	[[nodiscard]] bool IsAtScalabilityBaseline() const;

	/** Returns the horizontal camera sensitivity multiplier. */
	[[nodiscard]] float GetSensitivityX() const;

	/** Sets the horizontal sensitivity multiplier, clamped to 0.2–5.0. */
	void SetSensitivityX(float InValue);

	/** Returns the vertical camera sensitivity multiplier. */
	[[nodiscard]] float GetSensitivityY() const;

	/** Sets the vertical sensitivity multiplier, clamped to 0.2–5.0. */
	void SetSensitivityY(float InValue);

	/** Returns whether horizontal mouse input is inverted. */
	[[nodiscard]] bool GetInvertMouseX() const;

	/** Controls horizontal mouse inversion. */
	void SetInvertMouseX(bool InValue);

	/** Returns whether vertical mouse input is inverted. */
	[[nodiscard]] bool GetInvertMouseY() const;

	/** Controls vertical mouse inversion. */
	void SetInvertMouseY(bool InValue);

	/** Returns the camera turning smoothing amount. */
	[[nodiscard]] float GetSmoothTurning() const;

	/** Sets the turning smoothing amount, clamped to 0–1. */
	void SetSmoothTurning(float InValue);

	/** Returns the brightness setting on the 20–80 scale. */
	[[nodiscard]] float GetBrightness() const;

	/** Applies brightness immediately, clamped to 20–80. */
	void SetBrightness(float InValue);

	/** Returns the selected anti-aliasing or upscaling option. */
	[[nodiscard]] EImageFidelityMode::Type GetImageFidelityMode() const;

	/** Selects a fidelity mode, applies its base rendering settings, and requests a UI refresh. */
	void SetImageFidelityMode(EImageFidelityMode::Type InValue);

	/** Returns the render resolution percentage used when TSR is selected. */
	[[nodiscard]] float GetTSRPercentage() const;

	/** Sets the TSR render resolution percentage, clamped to 10–200, and reapplies fidelity settings. */
	void SetTSRPercentage(float InValue);

	/** Returns the motion blur level from 0 to 3. */
	[[nodiscard]] int32 GetMotionBlurAmount() const;

	/** Sets the motion blur level for the next settings apply. */
	void SetMotionBlurAmount(int32 InValue);

	/** Returns which Lumen features the user has enabled. */
	[[nodiscard]] ELumenActiveMode::Type GetLumenActiveMode() const;

	/** Applies the selected combination of Lumen lighting and reflections. */
	void SetLumenActiveMode(ELumenActiveMode::Type InValue);

	/** Returns the selected Lumen ray lighting mode. */
	[[nodiscard]] ELumenRayLightingMode::Type GetLumenRayLightingMode() const;

	/** Applies the selected Lumen ray lighting mode. */
	void SetLumenRayLightingMode(ELumenRayLightingMode::Type InValue);

	/** Returns the channel volume as a percentage. Unset audio channels return 100 and tags outside the audio category return 0. */
	[[nodiscard]] float GetAudioVolume(const FGameplayTag& Channel) const;

	/** Sets and applies the volume for a channel tag under the audio category, clamped to 0–100. */
	void SetAudioVolume(const FGameplayTag& Channel, float InVolume);

	/** Returns the stored quality levels used when reverting scalability. */
	[[nodiscard]] const FScalabilityBaseline& GetScalabilityBaseline() const;

	/** Applies settings for the game instance. Returns true when the initial hardware benchmark ran. */
	bool Initialize(UGameInstance& GameInst);

	/** Returns the selected resolution and window mode. */
	FResolutionOption GetResolutionOption() const;

	/** Previews a resolution and window mode. The previous option is restored if the change is declined or the dialog times out. */
	void SetResolutionOption(const FResolutionOption& InOption);

	/** Returns the default desktop-sized borderless option. */
	const FResolutionOption& GetDefaultResolutionOption() const;

	/** Returns the cached fullscreen and windowed options for the settings menu. */
	const TArray<FResolutionOption>& GenerateResolutionOptions() const;

	virtual UWorld* GetWorld() const override;
	virtual void SetToDefaults() override;
	virtual void ValidateSettings() override;
	virtual void ApplyNonResolutionSettings() override;
	virtual int32 GetOverallScalabilityLevel() const override;
	virtual void SetOverallScalabilityLevel(int32 Value) override;
	virtual void RunHardwareBenchmark(int32 WorkScale = 10, float CPUScale = 1.0f, float GPUScale = 1.0f) override;
	virtual void LoadSettings(bool bForceReload = false) override;

	/** Returns the engine event used to request a settings UI refresh. */
	[[nodiscard]] FOnGameUserSettingsUINeedsUpdate& GetOnUIUpdate();

	/** Returns the event broadcast after non-resolution settings have been applied. */
	[[nodiscard]] FSimpleMulticastDelegate::RegistrationType& GetOnSettingsApplied()
	{
		return OnSettingsAppliedEvent;
	}

	void ApplyBrightness() const;
	void ApplyMotionBlur() const;
	void ApplyLumenSettings() const;
	void ApplyFidelitySettings() const;
	void ApplyAudioVolume(const FGameplayTag& Channel) const;

protected:

	FSimpleMulticastDelegate OnSettingsAppliedEvent;

	void OnResolutionDialogClosed(int32 ButtonIndex);

private:

	FScalabilityBaseline ScalabilityBaseline;
	TOptional<FResolutionOption> OldResolution;
	TWeakObjectPtr<UGameInstance> GameInstance;
	TWeakObjectPtr<AToroWorldSettings> WorldSettings;

	UPROPERTY(Config)
	bool bFirstLoad;

	UPROPERTY(Config)
	float SensitivityX;

	UPROPERTY(Config)
	float SensitivityY;

	UPROPERTY(Config)
	bool bInvertMouseX;

	UPROPERTY(Config)
	bool bInvertMouseY;

	UPROPERTY(Config)
	float SmoothTurning;

	UPROPERTY(Config)
	float Brightness;

	UPROPERTY(Config)
	uint8 ImageFidelityMode;

	UPROPERTY(Config)
	float TSRPercentage;

	UPROPERTY(Config)
	int32 MotionBlurAmount;

	UPROPERTY(Config)
	uint8 LumenActiveMode;

	UPROPERTY(Config)
	uint8 LumenRayLightingMode;

	UPROPERTY(Config)
	TArray<FUserAudioVolume> AudioVolumes;
};
