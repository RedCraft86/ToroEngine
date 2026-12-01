// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "GameFramework/Actor.h"
#include "ToroActor.generated.h"

/**
 * Base actor with a Toro scene root and opt-in editor viewport ticking.
 * Actor ticking is disabled by default.
 */
UCLASS(Blueprintable, BlueprintType, meta = (ChildCanTick = true))
class TOROCORE_API AToroActor : public AActor
{
	GENERATED_BODY()

public:

	AToroActor();

protected:

	/** Root component that provides the actor's transform and attachment point. */
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = Subobjects)
	TObjectPtr<class UToroSceneComponent> SceneRoot;

#if WITH_EDITORONLY_DATA
	/** Allows the actor to tick in editor viewports when actor ticking is enabled. */
	UPROPERTY(EditDefaultsOnly, Category = Tick)
	bool bTickInEditor = false;
#endif

	virtual void Tick(float DeltaSeconds) override;
#if WITH_EDITOR
	virtual bool ShouldTickIfViewportsOnly() const override
	{
		return bTickInEditor;
	}
#endif
};
