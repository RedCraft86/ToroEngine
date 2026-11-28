// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "UObject/Interface.h"
#include "Engine/LatentActionManager.h"

namespace ToroUtilities
{
	/** Returns whether the target is valid and implements the specified Unreal interface. */
	template<typename Interface>
	[[nodiscard]] bool Implements(const UObject* Target)
	{
		static_assert(TIsDerivedFrom<Interface, UInterface>::Value, "T must derive from UInterface");
		return IsValid(Target) && Target->Implements<Interface>();
	}

	/**
	 * Resolves a world from the given context. Use on the game thread.
	 * @param bFindPossible Fall back to the current play world or global world if the context provides no valid world.
	 * @return The resolved world, or nullptr if no valid world is found.
	 */
	[[nodiscard]] TOROCORE_API UWorld* GetWorld(const UObject* Context, bool bFindPossible = false);

	/**
	 * Creates latent action info with a fresh action ID. Use on the game thread.
	 * @param Target Object to run the callback on. In FVoidCoroutine functions, this is needed even without linkage.
	 * @param FuncName Callback on the target to invoke when the action completes. Use NAME_None to omit the callback.
	 * @param Linkage Continuation index passed to the callback. Ignored when no callback is specified.
	 */
	[[nodiscard]] TOROCORE_API FLatentActionInfo LatentInfo(UObject* Target, FName FuncName = NAME_None, int32 Linkage = 0);
}
