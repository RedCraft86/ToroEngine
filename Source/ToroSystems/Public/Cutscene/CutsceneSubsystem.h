// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Subsystems/WorldSubsystem.h"
#include "CutsceneSubsystem.generated.h"

class ALevelSequenceActor;
class UToroCutsceneWidget;
class USubtitleMovieSection;

UCLASS(MinimalAPI, NotBlueprintable, BlueprintType)
class UCutsceneSubsystem final : public UWorldSubsystem
{
	GENERATED_BODY()

	friend class UToroCutsceneWidget;
	friend class USubtitleMovieInstance;

public:

	DECLARE_MULTICAST_DELEGATE(FOnCutsceneEvent)
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnSubtitlesChanged, const FText&)

	UFUNCTION(BlueprintCallable, Category = Cutscene, DisplayName = "Start Cutscene", meta = (DefaultToSelf = Target))
	static TOROSYSTEMS_API bool Start(const ALevelSequenceActor* Target);

	UFUNCTION(BlueprintCallable, Category = Cutscene,
		DisplayName = "Is In Cutscene", meta = (WorldContext = ContextObject))
	[[nodiscard]] static TOROSYSTEMS_API bool IsActive(const UObject* ContextObject);

	[[nodiscard]] FOnSubtitlesChanged::RegistrationType& OnSubtitlesChanged()
	{
		return OnSubtitlesChangedEvent;
	}

	[[nodiscard]] FOnCutsceneEvent::RegistrationType& OnCutsceneStarted()
	{
		return OnCutsceneStartedEvent;
	}

	[[nodiscard]] FOnCutsceneEvent::RegistrationType& OnCutsceneEnded()
	{
		return OnCutsceneEndedEvent;
	}

private:

	TWeakObjectPtr<UToroCutsceneWidget> CutsceneWidget;
	TWeakObjectPtr<const ALevelSequenceActor> CutsceneActor;
	TWeakObjectPtr<const USubtitleMovieSection> SubtitleSection;
	FOnSubtitlesChanged OnSubtitlesChangedEvent;
	FOnCutsceneEvent OnCutsceneStartedEvent;
	FOnCutsceneEvent OnCutsceneEndedEvent;

	bool IsSkippable() const;
	void SkipCutscene() const;
	bool StartCutscene(const ALevelSequenceActor* Target);
	void PushSubtitle(const USubtitleMovieSection* InSection);
	void PullSubtitle(const USubtitleMovieSection* InSection);
	void OnSequenceEnded();

	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;
};
