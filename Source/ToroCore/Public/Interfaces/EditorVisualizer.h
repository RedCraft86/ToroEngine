// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UObject/Interface.h"
#include "EditorVisualizer.generated.h"

#if WITH_EDITOR
class FCanvas;
class FSceneView;
class FPrimitiveDrawInterface;
#endif

/**
 * Reflected marker for native actors and components that provide editor viewport guides.
 */
UINTERFACE(MinimalAPI, NotBlueprintable, NotBlueprintType)
class UEditorVisualizer : public UInterface
{
	GENERATED_BODY()
};

/**
 * Provides optional viewport drawing hooks for a selected actor or a component owned by one.
 * Implement either hook in C++ under WITH_EDITOR. The default hooks draw nothing.
 */
class TOROCORE_API IEditorVisualizer
{
	GENERATED_BODY()
#if WITH_EDITOR
public:

	/** Draws world-space guides for the current editor viewport view. */
	virtual void DrawEditorVisualization(const FSceneView& Scene, FPrimitiveDrawInterface& PDI) const {}

	/** Draws screen-space labels or overlays on the current editor viewport canvas. */
	virtual void DrawEditorVisualizationHUD(const FSceneView& Scene, FCanvas& Canvas) const {}
#endif
};
