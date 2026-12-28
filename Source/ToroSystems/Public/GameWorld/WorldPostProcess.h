// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Components/ActorComponent.h"
#include "Interfaces/Interface_PostProcessVolume.h"
#include "WorldPostProcess.generated.h"

/**
 * Low priority post process component used to define the game world's baseline settings.
 */
UCLASS(MinimalAPI, NotBlueprintable, BlueprintType, Within = ToroWorldSettings, HideCategories = (
	ComponentTick, Tags, AssetUserData, Replication, ComponentReplication,
	Activation, Variable, Navigation, Cooking, "Components|Activation"))
class UWorldPostProcess final : public UActorComponent, public IInterface_PostProcessVolume
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UWorldPostProcess();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = PostProcess, meta = (ShowOnlyInnerProperties))
	FPostProcessSettings Settings;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = PostProcess)
	float Priority;

	TOROSYSTEMS_API virtual FPostProcessVolumeProperties GetProperties() const override;
	TOROSYSTEMS_API virtual bool EncompassesPoint(FVector Point, float SphereRadius, float* OutDistToPoint) override;

#if DEBUG_POST_PROCESS_VOLUME_ENABLE
	FORCEINLINE virtual FString GetDebugName() const override
	{
		return TEXT("WorldPostProcess_") + GetName();
	}
#endif

private:

	UPROPERTY(VisibleAnywhere, Category = PostProcess, TextExportTransient, NonPIEDuplicateTransient, NonTransactional)
	FGuid VolumeGuid;

	virtual void OnRegister() override;
	virtual void OnUnregister() override;

	using Super::Deactivate;
	using Super::Activate;
	using Super::SetActive;
	using Super::SetAutoActivate;
	using Super::ToggleActive;
	using Super::DestroyComponent;

#if WITH_EDITORONLY_DATA
	virtual void Serialize(FArchive& Ar) override;
#endif
#if WITH_EDITOR
	virtual void PostInitProperties() override;
#endif
};
