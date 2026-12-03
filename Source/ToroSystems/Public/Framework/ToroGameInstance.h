// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Engine/GameInstance.h"
#include "ToroGameInstance.generated.h"

/**
 * Base game instance for the ToroEngine framework.
 */
UCLASS(MinimalAPI, Blueprintable, BlueprintType)
class UToroGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UToroGameInstance();

	/**
	 * Returns the context's Toro game instance, or nullptr if no matching instance exists.
	 * @param Class Optional subclass filter. Leave unset to accept any Toro game instance.
	 */
	UFUNCTION(BlueprintPure, Category = ToroEngine,
		meta = (WorldContext = ContextObject, DeterminesOutputType = Class))
	[[nodiscard]] static TOROSYSTEMS_API UToroGameInstance* GetGameInstance(
		const UObject* ContextObject, TSubclassOf<UToroGameInstance> Class);

	/** Returns the context's game instance as T, or nullptr if no compatible instance exists. */
	template<typename T = UToroGameInstance>
	[[nodiscard]] static T* Get(const UObject* Context)
	{
		static_assert(TIsDerivedFrom<T, UToroGameInstance>::Value,
			"T must derive from UToroGameInstance");
		return Cast<T>(GetGameInstance(Context, T::StaticClass()));
	}
};
