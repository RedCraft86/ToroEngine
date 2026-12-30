// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "GameFramework/Actor.h"
#include "UObject/SoftObjectPtr.h"
#include "DataTypes/InlineCurves.h"
#include "SkyCreatorAudio.generated.h"

class USoundBase;
class ASkyCreator;
class APlayerCameraManager;
class UAudioComponent;
class USceneComponent;

/**
 * Plays rain, wind, and thunder driven by the world's Sky Creator actor.
 * Samples coverage around the first player's camera to muffle weather audio.
 */
UCLASS(MinimalAPI, NotBlueprintable, BlueprintType, PrioritizeCategories = (Settings), HideCategories = (
	Display, Tick, Input, Collision, Physics, Rendering, RayTracing, Replication, Networking,
	AI, Game, Cooking, HLOD, DataLayers, WorldPartition, Level, LevelInstance))
class ASkyCreatorAudio final : public AActor
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API ASkyCreatorAudio();

	/** Fades weather audio to the given volume factor over InterpTime seconds. Pass 1 to restore it. */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = SkyCreator)
	TOROSYSTEMS_API void DipSound(float Value, float InterpTime = 1.0f) const;

private:

	UPROPERTY(VisibleDefaultsOnly, Category = Subobjects)
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleDefaultsOnly, Category = Subobjects)
	TObjectPtr<UAudioComponent> RainAudio;

	UPROPERTY(VisibleDefaultsOnly, Category = Subobjects)
	TObjectPtr<UAudioComponent> WindAudio;

	UPROPERTY(VisibleDefaultsOnly, Category = Subobjects)
	TObjectPtr<UAudioComponent> NearThunderAudio;

	UPROPERTY(VisibleDefaultsOnly, Category = Subobjects)
	TObjectPtr<UAudioComponent> FarThunderAudio;

	/** Sky Creator to follow. If unavailable, searches the current world. */
	UPROPERTY(EditAnywhere, Category = Settings)
	TSoftObjectPtr<ASkyCreator> SkyCreator;

	/** Maximum distance for coverage traces from the camera. */
	UPROPERTY(EditAnywhere, Category = "Settings|Occlusion", meta = (ClampMin = 10.0f, UIMin = 10.0f, Units = "cm"))
	float OcclusionTraceDistance = 3000.0f;

	/** Maps camera coverage from 0 (open) to 1 (covered) to a volume multiplier. */
	UPROPERTY(EditAnywhere, Category = "Settings|Occlusion")
	FInlineFloatCurve VolumeCoverageCurve;

	/** Maps camera coverage from 0 (open) to 1 (covered) to the low-pass cutoff in Hz. */
	UPROPERTY(EditAnywhere, Category = "Settings|Occlusion")
	FInlineFloatCurve LowPassCoverageCurve;

	/** Caps the distance of the playback position from the camera while preserving strike direction. */
	UPROPERTY(EditAnywhere, Category = "Settings|Thunder", meta = (ClampMin = 10.0f, UIMin = 10.0f, Units = "cm"))
	float ThunderSpatialDistance = 500.0f;

	/** Maximum actual strike distance that selects the near thunder sound. */
	UPROPERTY(EditAnywhere, Category = "Settings|Thunder", meta = (ClampMin = 0.0f, UIMin = 0.0f, Units = "cm"))
	float NearThunderDistance = 2000000.0f;

	UPROPERTY(EditAnywhere, Category = "Settings", AdvancedDisplay)
	TObjectPtr<USoundBase> WindSound;

	UPROPERTY(EditAnywhere, Category = "Settings", AdvancedDisplay)
	TObjectPtr<USoundBase> RainSound;

	UPROPERTY(EditAnywhere, Category = "Settings", AdvancedDisplay, DisplayName = "Thunder Sound (Near)")
	TObjectPtr<USoundBase> ThunderSound_Near;

	UPROPERTY(EditAnywhere, Category = "Settings", AdvancedDisplay, DisplayName = "Thunder Sound (Far)")
	TObjectPtr<USoundBase> ThunderSound_Far;

	float WeatherVolume = 1.0f;
	float LowPassFilter = MAX_FILTER_FREQUENCY;
	TMap<TWeakObjectPtr<UAudioComponent>, float> BaseVolumes;
	TWeakObjectPtr<APlayerCameraManager> CameraManager;
	TWeakObjectPtr<ASkyCreator> BoundSky;

	ASkyCreator* GetSky();
	APlayerCameraManager* GetCameraManager();

	void UpdateSound();
	void UpdateOcclusion();
	UFUNCTION() void OnLightning(FVector Position);

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void OnConstruction(const FTransform& Transform) override;
};
