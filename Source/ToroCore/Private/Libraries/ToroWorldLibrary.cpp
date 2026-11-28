// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Libraries/ToroWorldLibrary.h"
#include "Utilities/ToroUtilities.h"
#include "Engine/LevelScriptActor.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/Class.h"
#include "Engine/World.h"
#include "Engine/Level.h"

UWorld* UToroWorldLibrary::GetWorldContext(const UObject* Target, bool bFindPossible)
{
	return ToroUtilities::GetWorld(Target, bFindPossible);
}

void UToroWorldLibrary::ReloadLevel(const UObject* ContextObject, bool bAbsolute, const FString& Options)
{
	if (IsValid(ContextObject))
	{
		UGameplayStatics::OpenLevel(
			ContextObject,
			*UGameplayStatics::GetCurrentLevelName(ContextObject),
			bAbsolute,
			Options
		);
	}
}

void UToroWorldLibrary::CallRemoteEvent(const UObject* ContextObject, FName EventName)
{
	if (EventName.IsNone())
	{
		return;
	}

	if (const UWorld* World = ToroUtilities::GetWorld(ContextObject))
	{
		for (const ULevel* Level : World->GetLevels())
		{
			if (!Level || !Level->bIsVisible)
			{
				continue;
			}

			if (ALevelScriptActor* ScriptActor = Level->GetLevelScriptActor())
			{
				UFunction* Event = ScriptActor->FindFunction(EventName);
				if (Event && Event->NumParms == 0)
				{
					ScriptActor->ProcessEvent(Event, nullptr);
				}
			}
		}
	}
}
