// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Engine/TimerHandle.h"
#include "Templates/SubclassOf.h"
#include "TriggerBehaviorBase.h"
#include "OverlapTriggerBehavior.generated.h"

/**
 * Starts a trigger when an allowed actor overlaps the owning actor.
 * Checks existing overlaps at startup and ends the trigger when its instigator leaves.
 */
UCLASS(MinimalAPI, NotBlueprintable, ClassGroup = (Behaviors), meta = (BlueprintSpawnableComponent))
class UOverlapTriggerBehavior final : public UTriggerBehaviorBase
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UOverlapTriggerBehavior();

private:

	/** Actor classes allowed to start the trigger, including their subclasses. An empty set allows none. */
	UPROPERTY(EditAnywhere, Category = Settings)
	TSet<TSubclassOf<AActor>> AllowedActors;

	FTimerHandle InitialOverlapTimer;

	void CheckInitialOverlaps();
	[[nodiscard]] bool IsAllowedActor(const AActor* Actor);

	UFUNCTION() void OnBeginOverlap(AActor* ThisOwner, AActor* OtherActor);
	UFUNCTION() void OnEndOverlap(AActor* ThisOwner, AActor* OtherActor);

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
};
