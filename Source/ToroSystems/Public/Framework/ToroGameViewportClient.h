// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UE5Coro.h"
#include "Misc/Optional.h"
#include "CommonGameViewportClient.h"
#include "ToroGameViewportClient.generated.h"

UCLASS(MinimalAPI, Blueprintable, BlueprintType)
class UToroGameViewportClient : public UCommonGameViewportClient
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UToroGameViewportClient();

	/**
	 * Returns the context's Toro viewport client, or nullptr if none matches.
	 * @param Class Optional subclass filter. Leave unset to accept any Toro viewport client.
	 */
	UFUNCTION(BlueprintPure, Category = ToroEngine,
		meta = (WorldContext = ContextObject, DeterminesOutputType = Class))
	[[nodiscard]] static TOROSYSTEMS_API UToroGameViewportClient* GetGameViewportClient(
		const UObject* ContextObject, TSubclassOf<UToroGameViewportClient> Class);

	/** Returns the context's viewport client as T, or nullptr if no compatible client exists. */
	template<typename T = UToroGameViewportClient>
	[[nodiscard]] static T* Get(const UObject* Context)
	{
		static_assert(TIsDerivedFrom<T, UToroGameViewportClient>::Value,
			"T must derive from UToroGameViewportClient");
		return Cast<T>(GetGameViewportClient(Context, T::StaticClass()));
	}
};
