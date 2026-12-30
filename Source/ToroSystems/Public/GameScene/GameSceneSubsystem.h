// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Containers/Ticker.h"
#include "Subsystems/WorldSubsystem.h"
#include "GameSceneSubsystem.generated.h"

class ASkyCreator;
class USceneProfile;
class UToroLoadingWidget;
class UDataLayerAsset;
enum class EDataLayerRuntimeState : uint8;

UCLASS(MinimalAPI, NotBlueprintable, BlueprintType)
class UGameSceneSubsystem final : public UWorldSubsystem
{
	GENERATED_BODY()

public:

	DECLARE_DELEGATE_OneParam(FLoadProfileCallback, bool);
	DECLARE_MULTICAST_DELEGATE(FOnLoadingFinished);

	[[nodiscard]] static TOROSYSTEMS_API UGameSceneSubsystem* Get(const UObject* Context);

	TOROSYSTEMS_API void LoadProfile(const USceneProfile* Profile, TFunction<void(bool)> Callback);

	[[nodiscard]] FOnLoadingFinished::RegistrationType& OnLoadingFinished()
	{
		return OnLoadingFinishedEvent;
	}

private:

	UPROPERTY(Transient)
	TObjectPtr<const USceneProfile> ActiveProfile;

	FTSTicker::FDelegateHandle CheckTimer;
	TWeakObjectPtr<ASkyCreator> SkyCreator;
	TMap<TObjectPtr<UDataLayerAsset>, EDataLayerRuntimeState> DataLayers;
	TWeakObjectPtr<UToroLoadingWidget> LoadingWidget;
	FOnLoadingFinished OnLoadingFinishedEvent;
	FLoadProfileCallback LoadProfileCallback;

	void ProcessProfile();
	bool CheckProfileCompletion(float DeltaTime);
	void ExecuteLoadCallback(bool bSuccess);

	virtual void Deinitialize() override;
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;
	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;
};
