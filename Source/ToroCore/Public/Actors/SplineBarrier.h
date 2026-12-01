// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "GameFramework/Actor.h"
#include "SplineBarrier.generated.h"

class UBoxComponent;
class USplineComponent;
class IConsoleVariable;
#if WITH_EDITORONLY_DATA
class UTextRenderComponent;
#endif

UCLASS(MinimalAPI, NotBlueprintable, BlueprintType, PrioritizeCategories = (Settings), HideCategories = (
	Display, Tick, Input, Collision, Physics, Rendering, RayTracing, Replication, Networking,
	AI, Game, Cooking, HLOD, DataLayers, WorldPartition, Level, LevelInstance))
class ASplineBarrier final : public AActor
{
	GENERATED_BODY()

public:

	ASplineBarrier();

protected:

	UPROPERTY(VisibleDefaultsOnly, Category = Subobjects)
	TObjectPtr<USplineComponent> RootSpline;

	UPROPERTY(EditAnywhere, Category = Settings)
	TSet<int32> SkipIndices;

	UPROPERTY()
	TArray<TObjectPtr<UBoxComponent>> WallSections;

#if WITH_EDITORONLY_DATA
	UPROPERTY()
	TArray<TObjectPtr<UTextRenderComponent>> SectionLabels;
#endif

	void OnVisualCVarChanged(IConsoleVariable* Variable);

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void OnConstruction(const FTransform& Transform) override;
#if WITH_EDITOR
	virtual void EditorApplyScale(const FVector& DeltaScale, const FVector* PivotLocation,
		bool bAltDown, bool bShiftDown, bool bCtrlDown) override;
#endif
};
