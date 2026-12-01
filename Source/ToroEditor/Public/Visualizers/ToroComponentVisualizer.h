// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UnrealEdGlobals.h"
#include "ComponentVisualizer.h"
#include "Components/ActorComponent.h"
#include "Editor/UnrealEdEngine.h"
#include "Utilities/ToroLogging.h"

/**
 * Base for component visualizers registered with the Unreal editor.
 * Register after the editor engine is available and unregister during module shutdown.
 */
class TOROEDITOR_API FToroComponentVisualizer : public FComponentVisualizer
{
	static inline TMap<FName, TWeakPtr<FComponentVisualizer>> RegisteredEntries = {};

public:

	/**
	 * Registers a default-constructible visualizer for the component class and calls its OnRegister hook.
	 * Returns the component class name on success, or NAME_None if registration is unavailable
	 * or the class already has a visualizer.
	 */
	template<typename Visualizer, typename Component>
	static FName Register()
	{
		static_assert(TIsDerivedFrom<Visualizer, FToroComponentVisualizer>::Value,
			"Visualizer must derive from FToroComponentVisualizer");

		static_assert(TIsDerivedFrom<Component, UActorComponent>::Value,
			"Component must be a UClass derived from UActorComponent");

		if (!GUnrealEd)
		{
			TORO_LOG(Warning, TEXT("Attempting to register while GUnrealEd is null."));
			return NAME_None;
		}

		const FName EntryName = Component::StaticClass()->GetFName();
		if (EntryName.IsNone())
		{
			TORO_LOG(Warning, TEXT("Attempting to register with an invalid component."));
			return NAME_None;
		}

		if (RegisteredEntries.Contains(EntryName) || GUnrealEd->FindComponentVisualizer(EntryName).IsValid())
		{
			TORO_LOG(Warning, TEXT("Component visualizer for %s already exists."), *EntryName.ToString());
			return NAME_None;
		}

		const TSharedPtr<FComponentVisualizer> VisInstance = MakeShared<Visualizer>();
		GUnrealEd->RegisterComponentVisualizer(EntryName, VisInstance);
		RegisteredEntries.Add(EntryName, VisInstance);
		VisInstance->OnRegister();

		TORO_LOG(Info, TEXT("Registered component visualizer: %s"), *EntryName.ToString());
		return EntryName;
	}

	/** Removes all visualizers still registered with the editor through this helper. */
	static void UnregisterAll()
	{
		if (GUnrealEd)
		{
			for (const TPair<FName, TWeakPtr<FComponentVisualizer>>& Entry : RegisteredEntries)
			{
				const TSharedPtr<FComponentVisualizer> RegisteredVisualizer = Entry.Value.Pin();
				if (!Entry.Key.IsNone() && RegisteredVisualizer.IsValid()
					&& GUnrealEd->FindComponentVisualizer(Entry.Key) == RegisteredVisualizer)
				{
					GUnrealEd->UnregisterComponentVisualizer(Entry.Key);
					TORO_LOG(Info, TEXT("Unregistered component visualizer: %s"), *Entry.Key.ToString());
				}
			}
		}
		RegisteredEntries.Empty();
	}

protected:

	virtual void DrawVisualization(const UActorComponent* Component,
		const FSceneView* View,FPrimitiveDrawInterface* PDI) override {}

	virtual void DrawVisualizationHUD(const UActorComponent* Component,
		const FViewport* Viewport, const FSceneView* View, FCanvas* Canvas) override {}
};
