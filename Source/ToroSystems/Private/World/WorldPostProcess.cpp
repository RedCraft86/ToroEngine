// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "World/WorldPostProcess.h"

UWorldPostProcess::UWorldPostProcess(): Priority(0.0f)
{
	PrimaryComponentTick.bCanEverTick = false;
	PrimaryComponentTick.bStartWithTickEnabled = false;
	PrimaryComponentTick.TickGroup = TG_DuringPhysics;
	bAutoActivate = true;

	Settings.bOverride_BloomMethod = true;
	Settings.BloomMethod = BM_FFT;

	Settings.bOverride_AutoExposureMethod = true;
	Settings.AutoExposureMethod = AEM_Manual;
	Settings.bOverride_AutoExposureBias = true;
	Settings.AutoExposureBias = 10.0f;

	Settings.bOverride_DynamicGlobalIlluminationMethod = true;
	Settings.DynamicGlobalIlluminationMethod = EDynamicGlobalIlluminationMethod::Lumen;
	Settings.bOverride_ReflectionMethod = true;
	Settings.ReflectionMethod = EReflectionMethod::Lumen;
}

FPostProcessVolumeProperties UWorldPostProcess::GetProperties() const
{
	FPostProcessVolumeProperties Properties;
	Properties.Settings = &Settings;
	Properties.Priority = Priority;
	Properties.BlendRadius = 0.0f;
	Properties.BlendWeight = 1.0f;
	Properties.bIsEnabled = true;
	Properties.bIsUnbound = true;
	Properties.Size = DBL_MAX;
	Properties.VolumeGuid = VolumeGuid;
	return Properties;
}

bool UWorldPostProcess::EncompassesPoint(FVector, float, float* OutDistanceToPoint)
{
	if (OutDistanceToPoint)
	{
		*OutDistanceToPoint = 0.0f;
	}
	return true;
}

void UWorldPostProcess::OnRegister()
{
	Super::OnRegister();
	if (UWorld* World = GetWorld())
	{
		World->AddPostProcessVolume(this);
	}
}

void UWorldPostProcess::OnUnregister()
{
	if (UWorld* World = GetWorld())
	{
		World->RemovePostProcessVolume(this);
	}
	Super::OnUnregister();
}

#if WITH_EDITORONLY_DATA
void UWorldPostProcess::Serialize(FArchive& Ar)
{
	Super::Serialize(Ar);
	if (Ar.IsLoading())
	{
		Settings.OnAfterLoad();
	}
}
#endif
#if WITH_EDITOR
void UWorldPostProcess::PostInitProperties()
{
	Super::PostInitProperties();
	if (!IsTemplate() && !VolumeGuid.IsValid())
	{
		VolumeGuid = FGuid::NewDeterministicGuid(GetPathName());
	}
}
#endif
