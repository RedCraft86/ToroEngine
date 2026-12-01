// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "GameFramework/Character.h"
#include "ToroCharacter.generated.h"

/**
 * Base character with overridable look locations and optional editor viewport ticking.
 */
UCLASS(Abstract, Blueprintable, BlueprintType, meta = (ChildCanTick = true))
class TOROCORE_API AToroCharacter : public ACharacter
{
	GENERATED_BODY()

public:

	AToroCharacter();

	/** Returns whether the character has a look target. Use Location only when true. */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Character)
	bool GetLookTargetLocation(FVector& Location) const;

	/** Default native implementation supplies no look target. */
	virtual bool GetLookTargetLocation_Implementation(FVector& Location) const;

	/** Returns the world-space anchor for the character's gaze. Defaults to the character's base eye height. */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Character)
	FVector GetLookAnchorLocation() const;

	/** Default native implementation transforms the local base eye height into world space. */
	virtual FVector GetLookAnchorLocation_Implementation() const;

	/**
	 * Used for adding actors to levels or teleporting them to a new location.
	 * The result of this function is independent of the actor's current location and rotation.
	 * If the actor doesn't fit exactly at the location specified, tries to slightly move it out of walls and such if bNoCheck is false.
	 *
	 * @param DestLocation The target destination point
	 * @param DestRotation The target rotation at the destination
	 * @param bIsATest is true if this is a test movement, which shouldn't cause any notifications (used by AI pathfinding, for example)
	 * @param bNoCheck is true if we should skip checking for encroachment in the world or other actors
	 * @return true if the actor has been successfully moved, or false if it couldn't fit.
	 * 
	 * @note Additionally, aligns the player controller's control rotation with DestRotation after a teleport.
	 *       Test or unsuccessful teleports leave control rotation unchanged.
	 */
	virtual bool TeleportTo(const FVector& DestLocation, const FRotator& DestRotation,
		bool bIsATest = false, bool bNoCheck = false) override;

protected:
#if WITH_EDITORONLY_DATA
	/** Allows the character to tick in editor viewports when actor ticking is enabled. */
	UPROPERTY(EditDefaultsOnly, Category = Tick)
	bool bTickInEditor = false;
#endif

	virtual void Tick(float DeltaSeconds) override;
	virtual void PostInitializeComponents() override;
#if WITH_EDITOR
	virtual bool ShouldTickIfViewportsOnly() const override
	{
		return bTickInEditor;
	}
#endif
};
