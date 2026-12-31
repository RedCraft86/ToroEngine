// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#if WITH_EDITORONLY_DATA
#include "DataTypes/ToroButtonStruct.h"
#endif
#include <type_traits>
#include "WorldTypeTags.h"
#include "ToroWorldConfig.h"
#include "GameplayTagContainer.h"
#include "DataTypes/Accumulators.h"
#include "DataTypes/CachedGetter.h"
#include "Framework/ToroGameInstance.h"
#include "GameWorld/WorldAudioConfig.h"
#include "GameFramework/WorldSettings.h"
#include "StructUtils/InstancedStruct.h"
#include "ToroWorldSettings.generated.h"

class UWorldPostProcess;

/**
 * World settings for ToroEngine maps.
 * Uses AToroGameMode by default and provides fallback post-process settings.
 * 
 * Game systems can define FToroWorldConfig types for per-map settings.
 * Edit their values in World Settings and read them at runtime with GetConfig<T>().
 * 
 * Also forwards world begin play, tick, and end play to UToroGameInstance.
 */
UCLASS(Blueprintable, BlueprintType)
class TOROSYSTEMS_API AToroWorldSettings : public AWorldSettings
{
	GENERATED_BODY()

#if WITH_EDITOR
	friend class FToroWorldSettingsCustomization;
#endif
public:

	AToroWorldSettings();

	/**
	 * Returns the world's Toro settings, or nullptr if no world or matching settings are available.
	 * @param Class Optional subclass filter. Leave unset to accept any Toro world settings.
	 */
	UFUNCTION(BlueprintPure, Category = ToroEngine,
		meta = (WorldContext = ContextObject, DeterminesOutputType = Class))
	[[nodiscard]] static AToroWorldSettings* GetWorldSettings(
		const UObject* ContextObject, TSubclassOf<AToroWorldSettings> Class);

	/** Returns the world's settings as T, or nullptr if no compatible settings are available. */
	template<typename T = AToroWorldSettings>
	[[nodiscard]] static T* Get(const UObject* Context)
	{
		static_assert(TIsDerivedFrom<T, AToroWorldSettings>::Value,
			"T must derive from AToroWorldSettings");
		return Cast<T>(GetWorldSettings(Context, T::StaticClass()));
	}

	/**
	 * Sets this source's dip for the selected audio type on the current world's settings.
	 * Values are clamped to 0 (no dip) through 1 (mute). The highest active request wins.
	 * Requests from expired sources are removed during garbage collection.
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = WorldAudio)
	void RequestAudioDip(const UObject* Source, EWorldAudioType Type, float Value) const;

	/** Releases this source's dip so the highest remaining request takes effect. */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = WorldAudio)
	void ClearAudioDip(const UObject* Source, EWorldAudioType Type) const;

	/** Returns the world settings' fallback post-process component. */
	[[nodiscard]] UWorldPostProcess* GetPostProcess() const
	{
		return PostProcess;
	}

	/** Returns whether this instance is the world's primary settings actor, determined at BeginPlay. */
	[[nodiscard]] bool IsMainWorldSettings() const
	{
		return bIsMainWorldSettings;
	}

	/** Returns the type of the world that this world settings declare. */
	[[nodiscard]] const FGameplayTag& GetWorldType() const
	{
		return WorldType;
	}

	/** Checks if the current world type is the inputted type. */
	[[nodiscard]] static bool IsWorldType(const UObject* Context, const FGameplayTag& InType)
	{
		const AToroWorldSettings* Settings = WorldTypeTags::IsValid(InType) ? Get(Context) : nullptr;
		return IsValid(Settings) && Settings->GetWorldType() == InType;
	}

	/**
	 * Returns the config stored as exactly T, or nullptr if that type is absent.
	 * A config refresh can invalidate the returned pointer.
	 */
	template<typename T>
	[[nodiscard]] const T* GetConfig() const
	{
		static_assert(TModels<CStaticStructProvider, T>::Value,
			"T must be an unreal-reflected USTRUCT");

		static_assert(TIsDerivedFrom<T, FToroWorldConfig>::Value,
			"T must derive from FToroWorldConfig");

		static_assert(!std::is_same_v<T, FToroWorldConfig>,
			"T must be a concrete type derived from FToroWorldConfig");

		const UScriptStruct* StructType = T::StaticStruct();
		for (const TInstancedStruct<FToroWorldConfig>& Config : Configs)
		{
			if (Config.IsValid() && Config.GetScriptStruct() == StructType)
			{
				return Config.GetPtr<T>();
			}
		}

		return nullptr;
	}

	/**
	 * Looks up config through the world settings for Context's world.
	 * Returns nullptr if the settings is unavailable or the payload is missing or incompatible.
	 * The returned pointer follows the same borrowing rules as the instance overload.
	 */
	template<typename T>
	[[nodiscard]] static const T* GetConfig(const UObject* Context)
	{
		const AToroWorldSettings* Settings = Get(Context);
		return IsValid(Settings) ? Settings->GetConfig<T>() : nullptr;
	}

protected:

	/** Provides the world's fallback post-process settings. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = PostProcess)
	TObjectPtr<UWorldPostProcess> PostProcess;

	/** Per-map settings contributed by game systems. Each config type has its own entry. */
	UPROPERTY(EditAnywhere, Category = WorldConfigs)
	TArray<TInstancedStruct<FToroWorldConfig>> Configs;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = World, meta = (Categories = "World"))
	FGameplayTag WorldType;

	/** Whether this actor is the world's primary settings instance, determined at BeginPlay. */
	UPROPERTY(BlueprintReadOnly, Category = WorldSettings)
	bool bIsMainWorldSettings;

	TSharedPtr<TMapAccumulator<float>> DiegeticDips;
	TSharedPtr<TMapAccumulator<float>> NonDiegeticDips;
	TCachedGetter<UToroGameInstance> GameInstance;

	void UpdateDiegeticAudio() const;
	void UpdateNonDiegeticAudio() const;

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void Tick(float DeltaSeconds) override;

#if WITH_EDITOR
	virtual void PostLoad() override;
	virtual void PostActorCreated() override;
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif

private:

#if WITH_EDITORONLY_DATA
	/** Adds missing config types and removes invalid entries while preserving existing config values. */
	UPROPERTY(EditAnywhere, Category = WorldConfigs, DisplayName = "Refresh Configs", meta = (WholeRowButton))
	FToroButtonStruct RefreshConfigsButton;
#endif

#if WITH_EDITOR
	void PruneInvalidConfigs();
	void RefreshWorldConfigs(bool bTransactional = false);
#endif
};
