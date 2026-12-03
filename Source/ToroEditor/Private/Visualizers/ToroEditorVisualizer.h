// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "EdMode.h"
#include "Selection.h"
#include "LevelEditor.h"
#include "ILevelEditor.h"
#include "EditorModeManager.h"
#include "Interfaces/EditorVisualizer.h"
#include "Modules/ModuleManager.h"
#include "EditorModeRegistry.h"
#include "SceneInterface.h"
#include "Editor.h"

/**
 * Hidden Level Editor mode that draws guides for selected actors and their owned components.
 * Objects opt in through IEditorVisualizer. The mode runs alongside the visible editing mode.
 */
class FToroEditorVisualizer final : public FEdMode
{
public:

	/** Identifier for the hidden visualization mode. */
	static inline const FEditorModeID ModeID { TEXT("ToroEditorVisualizer") };

	/** Registers the mode and activates it when the Level Editor is ready. */
	static void Register()
	{
		FEditorModeRegistry::Get().RegisterMode<FToroEditorVisualizer>(ModeID, INVTEXT("ToroEditorVisualizer"));
		FLevelEditorModule& Module = FModuleManager::LoadModuleChecked<FLevelEditorModule>("LevelEditor");
		LevelEditorCreatedHandle = Module.OnLevelEditorCreated().AddStatic(&FToroEditorVisualizer::Activate, true);
		Activate(Module.GetFirstLevelEditor(), false);
	}

	/** Removes the Level Editor callback and unregisters the mode during module shutdown. */
	static void Unregister()
	{
		if (FLevelEditorModule* Module = FModuleManager::GetModulePtr<FLevelEditorModule>("LevelEditor"))
		{
			Module->OnLevelEditorCreated().Remove(LevelEditorCreatedHandle);
			if (Module->GetFirstLevelEditor())
			{
				FEditorModeTools& ModeTools = GLevelEditorModeTools();
				ModeTools.RemoveDefaultMode(ModeID);
				ModeTools.DeactivateMode(ModeID);
			}
		}
		FEditorModeRegistry::Get().UnregisterMode(ModeID);
	}

private:

	static inline FDelegateHandle LevelEditorCreatedHandle = {};
	static void Activate(TSharedPtr<ILevelEditor> LevelEditor, bool bActivateDefaults)
	{
		if (LevelEditor)
		{
			FEditorModeTools& ModeTools = GLevelEditorModeTools();
			ModeTools.AddDefaultMode(ModeID);
			if (bActivateDefaults)
			{
				ModeTools.ActivateDefaultMode();
			}
			else
			{
				ModeTools.ActivateMode(ModeID);
			}
		}
	}

	void DrawSelection(const FSceneView& View, TFunctionRef<void(const IEditorVisualizer&)> DrawFunc) const
	{
		const FSceneInterface* Scene = View.Family ? View.Family->Scene : nullptr;
		const UWorld* World = Scene ? Scene->GetWorld() : nullptr;
		if (!World || World->WorldType != EWorldType::Editor)
		{
			return;
		}

		const FEditorModeTools* ModeTools = GetModeManager();
		USelection* Selection = ModeTools ? ModeTools->GetSelectedActors() : nullptr;
		if (!Selection)
		{
			return;
		}

		for (FSelectionIterator It(*Selection); It; ++It)
		{
			const AActor* Actor = Cast<AActor>(*It);
			if (IsValid(Actor) && Actor->GetWorld() == World)
			{
				if (const IEditorVisualizer* Interface = Cast<IEditorVisualizer>(Actor))
				{
					DrawFunc(*Interface);
				}

				for (const UActorComponent* Component : Actor->GetComponents())
				{
					if (IsValid(Component))
					{
						if (const IEditorVisualizer* Interface = Cast<IEditorVisualizer>(Component))
						{
							DrawFunc(*Interface);
						}
					}
				}
			}
		}
	}

	virtual bool IsCompatibleWith(FEditorModeID OtherModeID) const override
	{
		return true;
	}

	virtual bool RequiresLegacyViewportInteractions() const override
	{
		return false;
	}

	virtual void Render(const FSceneView* View, FViewport*, FPrimitiveDrawInterface* PDI) override
	{
		if (View && PDI)
		{
			DrawSelection(*View, [&](const IEditorVisualizer& Native)
			{
				Native.DrawEditorVisualization(*View, *PDI);
			});
		}
	}

	virtual void DrawHUD(FEditorViewportClient*, FViewport*, const FSceneView* View, FCanvas* Canvas) override
	{
		if (View && Canvas)
		{
			DrawSelection(*View, [&](const IEditorVisualizer& Native)
			{
				Native.DrawEditorVisualizationHUD(*View, *Canvas);
			});
		}
	}
};
