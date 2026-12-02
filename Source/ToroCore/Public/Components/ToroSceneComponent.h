// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Components/SceneComponent.h"
#include "ToroSceneComponent.generated.h"

/**
 * Scene component with a Blueprint construction hook and an editor fallback sprite.
 * The sprite gives the component a viewport marker when its descendants provide no visualization.
 */
UCLASS(Blueprintable, BlueprintType, meta = (BlueprintSpawnableComponent, ChildCanTick = true))
class TOROCORE_API UToroSceneComponent : public USceneComponent
{
	GENERATED_BODY()

public:

	UToroSceneComponent();

protected:
#if WITH_EDITORONLY_DATA
	/** Allows an enabled component tick to run in editor worlds. */
	UPROPERTY(EditDefaultsOnly, Category = ComponentTick)
	bool TickInEditor = false;
#endif

	/** Runs on registration and eligible editor property changes. Keep setup safe to repeat. */
	UFUNCTION(BlueprintImplementableEvent, DisplayName = "Construction Script", meta = (ForceAsFunction = true))
	void ReceiveConstruction();
	virtual void OnConstruction();

	virtual void OnRegister() override;
#if WITH_EDITOR
	virtual void OnChildAttached(USceneComponent* ChildComponent) override;
	virtual void OnChildDetached(USceneComponent* ChildComponent) override;
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;

private:

	void CheckForSpriteVisualization() const;
#endif
};
