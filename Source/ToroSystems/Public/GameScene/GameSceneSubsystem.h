// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Containers/Map.h"
#include "Containers/Ticker.h"
#include "Subsystems/WorldSubsystem.h"
#include "Templates/Function.h"
#include "GameSceneSubsystem.generated.h"

class USceneProfile;
class UDataLayerAsset;
enum class EDataLayerRuntimeState : uint8;

/**
 * Applies a scene profile's sky settings and data-layer targets in game and PIE worlds.
 * Offers sky requests to world controllers until one accepts, then processes the layer targets.
 */
UCLASS(MinimalAPI, NotBlueprintable, BlueprintType)
class UGameSceneSubsystem final : public UWorldSubsystem
{
	GENERATED_BODY()

public:

	DECLARE_DELEGATE_OneParam(FLoadProfileCallback, bool);
	DECLARE_MULTICAST_DELEGATE(FOnLoadingFinished);

	/** Returns the scene subsystem for the context's world, or nullptr if unavailable. */
	[[nodiscard]] static TOROSYSTEMS_API UGameSceneSubsystem* Get(const UObject* Context);

	/**
	 * Applies a profile and waits for World Partition streaming when layer targets are present.
	 * The optional callback can run inline. It receives false for an invalid or superseded request,
	 * and true when processing finishes, even if no controller accepted the sky request or
	 * individual layer targets were skipped.
	 * World teardown drops pending callbacks.
	 */
	TOROSYSTEMS_API void LoadProfile(const USceneProfile* Profile, TFunction<void(bool)> Callback);

	/** Registers listeners for completed loads. Fires after the request's completion callback. */
	[[nodiscard]] FOnLoadingFinished::RegistrationType& OnLoadingFinished()
	{
		return OnLoadingFinishedEvent;
	}

private:

	UPROPERTY(Transient)
	TObjectPtr<const USceneProfile> ActiveProfile;

	FTSTicker::FDelegateHandle CheckTimer;
	uint64 LoadRequestId = 0;
	TMap<TObjectPtr<UDataLayerAsset>, EDataLayerRuntimeState> DataLayers;
	FOnLoadingFinished OnLoadingFinishedEvent;
	FLoadProfileCallback LoadProfileCallback;

	void ProcessProfile();
	bool CheckProfileCompletion(float DeltaTime);
	void ExecuteLoadCallback(bool bSuccess);

	virtual void Deinitialize() override;
	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;
};
