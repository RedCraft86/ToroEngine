// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Components/ActorComponent.h"
#include "ToroActorComponent.generated.h"

/**
 * Base actor component with a construction hook for Blueprint setup.
 * The hook can run repeatedly as the component registers or is edited.
 */
UCLASS(Abstract, Blueprintable, BlueprintType, meta = (ChildCanTick = true))
class TOROCORE_API UToroActorComponent : public UActorComponent
{
	GENERATED_BODY()

public:

	UToroActorComponent();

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
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif
};
