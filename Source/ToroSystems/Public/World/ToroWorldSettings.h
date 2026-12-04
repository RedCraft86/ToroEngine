// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "DataTypes/CachedGetter.h"
#include "GameFramework/WorldSettings.h"
#include "ToroWorldSettings.generated.h"

class UWorldPostProcess;
class UToroGameInstance;

/**
 * Base world settings for the ToroEngine framework.
 */
UCLASS(MinimalAPI, Blueprintable, BlueprintType)
class AToroWorldSettings : public AWorldSettings
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API AToroWorldSettings();

	/**
	 * Returns the world's Toro settings, or nullptr if no world or matching settings are available.
	 * @param Class Optional subclass filter. Leave unset to accept any Toro world settings.
	 */
	UFUNCTION(BlueprintPure, Category = ToroEngine,
		meta = (WorldContext = ContextObject, DeterminesOutputType = Class))
	[[nodiscard]] static TOROSYSTEMS_API AToroWorldSettings* GetWorldSettings(
		const UObject* ContextObject, TSubclassOf<AToroWorldSettings> Class);

	/** Returns the world's settings as T, or nullptr if no compatible settings are available. */
	template<typename T = AToroWorldSettings>
	[[nodiscard]] static T* Get(const UObject* Context)
	{
		static_assert(TIsDerivedFrom<T, AToroWorldSettings>::Value,
			"T must derive from AToroWorldSettings");
		return Cast<T>(GetWorldSettings(Context, T::StaticClass()));
	}

	[[nodiscard]] UWorldPostProcess* GetPostProcess() const
	{
		return PostProcess;
	}

	[[nodiscard]] FORCEINLINE bool IsMainWorldSettings() const
	{
		return bIsMainWorldSettings;
	}

protected:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = WorldSettings)
	TObjectPtr<UWorldPostProcess> PostProcess;

	UPROPERTY(BlueprintReadOnly, Category = WorldSettings)
	bool bIsMainWorldSettings;

	TCachedGetter<UToroGameInstance> GameInstance;

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void Tick(float DeltaSeconds) override;
};
