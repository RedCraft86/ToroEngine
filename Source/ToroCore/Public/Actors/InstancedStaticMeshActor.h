// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Engine/StaticMeshActor.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "InstancedStaticMeshActor.generated.h"

/**
 * Static mesh actor that builds instances from an editor-authored list of transforms.
 * Keeps one identity instance when the list is empty.
 */
UCLASS(MinimalAPI, ConversionRoot, ComponentWrapperClass, meta = (ChildCanTick = true))
class AInstancedStaticMeshActor : public AStaticMeshActor
{
	GENERATED_BODY()

public:

	TOROCORE_API AInstancedStaticMeshActor(const FObjectInitializer& ObjectInit);

#if WITH_EDITORONLY_DATA
	/** Mesh-component-local transforms used to rebuild the instances in the editor. */
	UPROPERTY(Category = StaticMesh, EditAnywhere, meta = (MakeEditWidget, DisplayPriority = 1))
	TArray<FTransform> Instances = { FTransform::Identity };
#endif

	/** Returns the mesh component cast to T, or nullptr if it has a different type. */
	template <typename T = UInstancedStaticMeshComponent>
	T* GetMeshComponent() const
	{
		return Cast<T>(GetStaticMeshComponent());
	}

#if WITH_EDITOR
	/** Rebuilds the component from Instances, clearing per-instance custom data. Has no effect while locked. */
	TOROCORE_API void UpdateInstances() const;

	/** Replaces Instances with copies of the component's current local transforms. */
	TOROCORE_API void CopyInstancesFromComponent();
#endif

protected:

	TOROCORE_API virtual void PostInitializeComponents() override;

#if WITH_EDITOR
	bool bLockInstances = false;

	TOROCORE_API virtual void OnConstruction(const FTransform& Transform) override;
#endif
};

/**
 * Static mesh actor that builds hierarchical instances from an editor-authored list of transforms.
 * Keeps one identity instance when the list is empty.
 */
UCLASS(MinimalAPI, ConversionRoot, ComponentWrapperClass, meta = (ChildCanTick = true))
class AHierarchicalInstancedStaticMeshActor : public AInstancedStaticMeshActor
{
	GENERATED_BODY()

public:

	TOROCORE_API AHierarchicalInstancedStaticMeshActor(const FObjectInitializer& ObjectInit);
};
