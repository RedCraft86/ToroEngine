// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "SkyCreator/SkyCreatorAudio.h"
#include "Camera/PlayerCameraManager.h"
#include "CollisionQueryParams.h"
#include "Components/AudioComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "SkyCreatorActor.h"
#include "Sound/SoundBase.h"
#include "UObject/ConstructorHelpers.h"

ASkyCreatorAudio::ASkyCreatorAudio()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
	PrimaryActorTick.TickGroup = TG_DuringPhysics;
	PrimaryActorTick.TickInterval = 0.1f;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	RainAudio = CreateDefaultSubobject<UAudioComponent>(TEXT("RainAudio"));
	RainAudio->SetupAttachment(GetRootComponent());
	RainAudio->SetAutoActivate(false);
	RainAudio->bAllowSpatialization = false;
	RainAudio->bCanPlayMultipleInstances = false;
	RainAudio->SetVolumeMultiplier(0.5f);

	WindAudio = CreateDefaultSubobject<UAudioComponent>(TEXT("WindAudio"));
	WindAudio->SetupAttachment(GetRootComponent());
	WindAudio->SetAutoActivate(false);
	WindAudio->bAllowSpatialization = false;
	WindAudio->bCanPlayMultipleInstances = false;
	WindAudio->SetVolumeMultiplier(0.5f);

	NearThunderAudio = CreateDefaultSubobject<UAudioComponent>(TEXT("NearThunderAudio"));
	NearThunderAudio->SetupAttachment(GetRootComponent());
	NearThunderAudio->SetAutoActivate(false);
	NearThunderAudio->bAllowSpatialization = true;
	NearThunderAudio->bCanPlayMultipleInstances = true;
	NearThunderAudio->SetVolumeMultiplier(0.5f);

	FarThunderAudio = CreateDefaultSubobject<UAudioComponent>(TEXT("FarThunderAudio"));
	FarThunderAudio->SetupAttachment(GetRootComponent());
	FarThunderAudio->SetAutoActivate(false);
	FarThunderAudio->bAllowSpatialization = true;
	FarThunderAudio->bCanPlayMultipleInstances = true;
	FarThunderAudio->SetVolumeMultiplier(0.5f);

	static ConstructorHelpers::FObjectFinder<USoundBase> WindCue(
		TEXT("/SkyCreatorPlugin/Sounds/Wind/A_SC_Wind_Cue.A_SC_Wind_Cue"));
	if (WindCue.Succeeded()) WindSound = WindCue.Object;

	static ConstructorHelpers::FObjectFinder<USoundBase> RainCue(
		TEXT("/SkyCreatorPlugin/Sounds/Rain/A_SC_Rain_Cue.A_SC_Rain_Cue"));
	if (RainCue.Succeeded()) RainSound = RainCue.Object;

	static ConstructorHelpers::FObjectFinder<USoundBase> ThunderNearCue(
		TEXT("/SkyCreatorPlugin/Sounds/Lightning/A_SC_Lightning_Cue.A_SC_Lightning_Cue"));
	if (ThunderNearCue.Succeeded()) ThunderSound_Near = ThunderNearCue.Object;

	static ConstructorHelpers::FObjectFinder<USoundBase> ThunderFarCue(
		TEXT("/SkyCreatorPlugin/Sounds/Lightning/A_SC_Thunder_Cue.A_SC_Thunder_Cue"));
	if (ThunderFarCue.Succeeded()) ThunderSound_Far = ThunderFarCue.Object;

	VolumeCoverageCurve.AddOrUpdatePoint(0.0f, 1.0f);
	VolumeCoverageCurve.AddOrUpdatePoint(1.0f, 0.6f);

	LowPassCoverageCurve.AddOrUpdatePoint(0.0f, MAX_FILTER_FREQUENCY);
	LowPassCoverageCurve.AddOrUpdatePoint(1.0f, 4500.0f);

#if WITH_EDITORONLY_DATA
	bIsSpatiallyLoaded = false; // Stop World Partition from unloading this
#endif
	bEnableAutoLODGeneration = false; // Exclude from HLODs
}

void ASkyCreatorAudio::DipSound(float Value, float InterpTime) const
{
	Value = FMath::Clamp(Value, 0.01f, 1.0f);
	InterpTime = FMath::Max(InterpTime, 0.1f);
	for (UAudioComponent* Audio : { WindAudio.Get(), RainAudio.Get(), NearThunderAudio.Get(), FarThunderAudio.Get() })
	{
		Audio->AdjustVolume(InterpTime, Value);
	}
}

ASkyCreator* ASkyCreatorAudio::GetSky()
{
	if (ASkyCreator* Sky = SkyCreator.LoadSynchronous())
	{
		return Sky;
	}

	SkyCreator = Cast<ASkyCreator>(UGameplayStatics::GetActorOfClass(this, ASkyCreator::StaticClass()));
	return SkyCreator.LoadSynchronous();
}

APlayerCameraManager* ASkyCreatorAudio::GetCameraManager()
{
	if (APlayerCameraManager* Manager = CameraManager.Get())
	{
		return Manager;
	}

	APlayerCameraManager* Manager = UGameplayStatics::GetPlayerCameraManager(this, 0);
	if (Manager)
	{
		CameraManager = Manager;
		AttachToComponent(Manager->GetTransformComponent(), FAttachmentTransformRules::SnapToTargetNotIncludingScale);
	}

	return Manager;
}

void ASkyCreatorAudio::UpdateSound()
{
	ASkyCreator* Sky = BoundSky.Get();
	if (!Sky)
	{
		Sky = GetSky();
		if (Sky)
		{
			Sky->OnLightningStrike.AddUniqueDynamic(this, &ASkyCreatorAudio::OnLightning);
			BoundSky = Sky;
		}
	}

	static const FName WindAmount(TEXT("WindAmount"));
	WindAudio->SetFloatParameter(WindAmount, IsValid(Sky)
		? FMath::Abs(Sky->GetWindSettings().WindSpeed) : 0.0f);

	static const FName RainAmount(TEXT("RainAmount"));
	RainAudio->SetFloatParameter(RainAmount, IsValid(Sky)
		? Sky->GetWeatherFXSettings().RainAmount : 0.0f);
}

void ASkyCreatorAudio::UpdateOcclusion()
{
	float Coverage;

	if (const APlayerCameraManager* CM = GetCameraManager())
	{
		const FVector Start = CM->GetCameraLocation();

		FCollisionQueryParams Params(SCENE_QUERY_STAT(SkyCreatorOcclusion), false);
		Params.AddIgnoredActor(CM->GetViewTarget());

		float Total = 0.0f;
		float Blocked = 0.0f;

		auto Trace = [&](float Pitch, float Yaw, float Weight)
		{
			Total += Weight;
			const FVector End = Start + FRotator(Pitch, Yaw, 0.0f).Vector() * OcclusionTraceDistance;
			if (GetWorld()->LineTraceTestByChannel(Start, End, ECC_Visibility, Params))
			{
				Blocked += Weight;
			}
		};

		Trace(90.0f, 0.0f, 3.0f); // Straight up

		for (int32 i = 0; i < 4; i++)
		{
			Trace(60.0f, i * 90.0f, 2.0f);
		}

		for (int32 i = 0; i < 8; i++)
		{
			Trace(20.0f, i * 45.0f, 1.0f);
		}

		Coverage = Blocked / Total;
	}
	else
	{
		Coverage = 1.0f;
	}

	WeatherVolume = VolumeCoverageCurve.GetValue(Coverage);
	LowPassFilter = LowPassCoverageCurve.GetValue(Coverage);
	for (UAudioComponent* Audio : { WindAudio.Get(), RainAudio.Get() })
	{
		Audio->SetLowPassFilterFrequency(LowPassFilter);
		Audio->SetLowPassFilterEnabled(LowPassFilter < MAX_FILTER_FREQUENCY);
		Audio->SetVolumeMultiplier(BaseVolumes.FindRef(Audio, 1.0f) * WeatherVolume);
		if (!Audio->IsPlaying())
		{
			Audio->Play();
		}
	}
}

void ASkyCreatorAudio::OnLightning(FVector Position)
{
	if (const APlayerCameraManager* CM = GetCameraManager())
	{
		const FVector CamPosition = CM->GetCameraLocation();
		const FVector ToStrike = Position - CamPosition;

		const bool bFarStrike = ToStrike.SizeSquared() > FMath::Square(static_cast<double>(NearThunderDistance));
		UAudioComponent* ThunderAudio = bFarStrike ? FarThunderAudio : NearThunderAudio;

		ThunderAudio->SetLowPassFilterFrequency(LowPassFilter);
		ThunderAudio->SetLowPassFilterEnabled(LowPassFilter < MAX_FILTER_FREQUENCY);
		ThunderAudio->SetVolumeMultiplier(BaseVolumes.FindRef(ThunderAudio, 1.0f) * WeatherVolume);
		ThunderAudio->SetWorldLocation(CamPosition + ToStrike.GetClampedToMaxSize(ThunderSpatialDistance));
		ThunderAudio->SetSound(bFarStrike ? ThunderSound_Far : ThunderSound_Near);
		ThunderAudio->Play();
	}
}

void ASkyCreatorAudio::BeginPlay()
{
	Super::BeginPlay();

	WindAudio->SetSound(WindSound);
	BaseVolumes.Add(WindAudio, WindAudio->VolumeMultiplier);

	RainAudio->SetSound(RainSound);
	BaseVolumes.Add(RainAudio, RainAudio->VolumeMultiplier);

	NearThunderAudio->SetSound(ThunderSound_Near);
	BaseVolumes.Add(NearThunderAudio, NearThunderAudio->VolumeMultiplier);

	FarThunderAudio->SetSound(ThunderSound_Far);
	BaseVolumes.Add(FarThunderAudio, FarThunderAudio->VolumeMultiplier);

	GetCameraManager();
	UpdateSound();
}

void ASkyCreatorAudio::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	UpdateOcclusion();
	UpdateSound();
}

void ASkyCreatorAudio::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (ASkyCreator* Sky = BoundSky.Get())
	{
		Sky->OnLightningStrike.RemoveDynamic(this, &ASkyCreatorAudio::OnLightning);
	}
	SkyCreator.Reset();
	BoundSky.Reset();
	CameraManager.Reset();
	Super::EndPlay(EndPlayReason);
}

void ASkyCreatorAudio::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	GetSky();
}
