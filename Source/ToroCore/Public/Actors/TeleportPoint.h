// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Engine/TargetPoint.h"
#include "TeleportPoint.generated.h"

class APawn;

/**
 * Marks a pawn teleport destination and facing direction.
 * Provides an editor placement preview and an optional support surface for pawns.
 */
UCLASS(MinimalAPI, NotBlueprintable, BlueprintType, PrioritizeCategories = (Tools), HideCategories = (
	Display, Tick, Input, Collision, Physics, Rendering, RayTracing, Replication, Networking,
	AI, Game, Cooking, HLOD, DataLayers, WorldPartition, Level, LevelInstance))
class ATeleportPoint : public ATargetPoint
{
	GENERATED_BODY()

public:

	ATeleportPoint();

	/**
	 * Finds the first point with the given actor tag in the current world, or returns nullptr.
	 * @note Prefer soft references to known points rather than using this function.
	 */
	UFUNCTION(BlueprintCallable, Category = TeleportPoint,
		DisplayName = "Find Teleport Point", meta = (WorldContext = ContextObject))
	static TOROCORE_API ATeleportPoint* Get(const UObject* ContextObject, FName SearchTag);

	/**
	 * Teleports a valid pawn to this point without an encroachment check.
	 * On success, also aligns a possessing player controller with the point's rotation.
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = TeleportPoint)
	TOROCORE_API virtual void Teleport(APawn* Target) const;

	/** Teleports player 0's pawn. Has no effect if that player has no pawn. */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = TeleportPoint)
	TOROCORE_API virtual void TeleportPlayer() const;

protected:

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> SupportPlane;

#if WITH_EDITORONLY_DATA
	UPROPERTY()
	TObjectPtr<class UCapsuleComponent> PreviewCapsule;

	/** Radius of the editor placement preview capsule, in centimeters. */
	UPROPERTY(EditAnywhere, Category = Settings, meta = (ClampMin = 5.0f, UIMin = 5.0f, Units = "cm"))
	float CapsuleRadius = 34.0f;

	/** Half-height of the preview capsule, in centimeters. Also sets the support plane depth. */
	UPROPERTY(EditAnywhere, Category = Settings, meta = (ClampMin = 10.0f, UIMin = 10.0f, Units = "cm"))
	float CapsuleHeight = 88.0f;

	/** Downward distance per floor trace, in centimeters. Zero disables snapping. */
	UPROPERTY(EditAnywhere, Category = Settings, meta = (ClampMin = 0.0f, UIMin = 0.0f, Units = "cm"))
	float FloorSearchRange = 250.0f;

	/** Preview capsule position recorded after the last automatic snap attempt. */
	UPROPERTY(VisibleAnywhere, Category = Settings, AdvancedDisplay)
	FVector LastPosition;
#endif

	/** Enables the editor support plane preview and its pawn collision during play. */
	UPROPERTY(EditAnywhere, Category = Settings)
	bool bUseSupportPlane;

#if WITH_EDITOR
	/** Moves the point so its preview capsule sits just above the detected floor. Leaves it in place if no floor is found. */
	UFUNCTION(CallInEditor, Category = Tools)
	void SnapToFloor();
#endif

	virtual void BeginPlay() override;
#if WITH_EDITOR
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void EditorApplyRotation(const FRotator& DeltaRotation,
		bool bAltDown, bool bShiftDown, bool bCtrlDown) override;
	virtual void EditorApplyScale(const FVector& DeltaScale, const FVector* PivotLocation,
		bool bAltDown, bool bShiftDown, bool bCtrlDown) override;
#endif
};
