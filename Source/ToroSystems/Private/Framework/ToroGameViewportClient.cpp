// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Framework/ToroGameViewportClient.h"
#include "Utilities/ToroUtilities.h"
#include "Engine/World.h"

UToroGameViewportClient::UToroGameViewportClient(): ScreenFade(0.0f)
{
}

UToroGameViewportClient* UToroGameViewportClient::GetGameViewportClient(
	const UObject* ContextObject, TSubclassOf<UToroGameViewportClient> Class)
{
	const UWorld* World = ToroEngine::GetWorld(ContextObject);
	if (!IsValid(World))
	{
		return nullptr;
	}

	UToroGameViewportClient* FoundObj = Cast<UToroGameViewportClient>(World->GetGameViewport());
	if (!IsValid(FoundObj) || (IsValid(Class) && !FoundObj->IsA(Class)))
	{
		return nullptr;
	}

	return FoundObj;
}

