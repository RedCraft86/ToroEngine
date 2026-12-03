// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "CoreMinimal.h"

class AActor;
class UObject;
class UWorld;

namespace ToroEditor::Validation
{
	/**
	 * Runs the object's native data validation and opens the results in the Message Log.
	 * @param LogName Message Log listing to use. NAME_None uses Unreal's Data Validation listing.
	 */
	TOROEDITOR_API void ValidateObject(const UObject* Target, FName LogName = NAME_None);

	/** Runs the asset's native data validation and opens the results in Asset Check. */
	TOROEDITOR_API void ValidateAsset(const UObject* Target);

	/** Runs native data validation on the actor and its components and opens the results in Map Check. */
	TOROEDITOR_API void ValidateActor(const AActor* Target);

	/** Validates the world's loaded actors and their components, including unsaved changes, and opens Map Check. */
	TOROEDITOR_API void ValidateWorld(const UWorld* Target);
}
