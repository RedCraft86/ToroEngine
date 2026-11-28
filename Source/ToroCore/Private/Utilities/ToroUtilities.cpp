// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Utilities/ToroUtilities.h"
#include "Engine/Engine.h"
#include "Engine/World.h"

namespace ToroUtilities
{
	UWorld* GetWorld(const UObject* Context, bool bFindPossible)
	{
		UWorld* World = nullptr;
		if (IsValid(Context))
		{
			World = Context->GetWorld();
		}

		if (!IsValid(World) && bFindPossible)
		{
			World = GEngine ? GEngine->GetCurrentPlayWorld() : nullptr;
			if (!IsValid(World))
			{
				World = GWorld.GetReference();
			}
		}

		return IsValid(World) ? World : nullptr;
	}

	FLatentActionInfo LatentInfo(UObject* Target, FName FuncName, int32 Linkage)
	{
		static int32 LatentId = 1000;
		if (LatentId == TNumericLimits<int32>::Max())
		{
			LatentId = 1000;
		}

		return FLatentActionInfo(FuncName.IsNone() ? INDEX_NONE : Linkage, LatentId++, *FuncName.ToString(), Target);
	}
}
