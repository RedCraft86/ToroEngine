// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Subsystems/WorldSubsystem.h"
#include "UObject/WeakObjectPtrTemplates.h"
#include "CutsceneSubsystem.generated.h"

class ALevelSequenceActor;
class UToroCutsceneWidget;
class USubtitleMovieSection;

/**
 * Manages one level sequence cutscene per gameplay world.
 * Opens the cutscene overlay and publishes subtitle and playback events.
 */
UCLASS(MinimalAPI, NotBlueprintable, BlueprintType)
class UCutsceneSubsystem final : public UWorldSubsystem
{
	GENERATED_BODY()

	friend class UToroCutsceneWidget;
	friend class USubtitleMovieInstance;

public:

	DECLARE_MULTICAST_DELEGATE(FOnCutsceneEvent)
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnSubtitlesChanged, const FText&)

	/**
	 * Opens the overlay and starts the target sequence.
	 * Returns false if the sequence is shorter than five seconds or cannot start.
	 */
	UFUNCTION(BlueprintCallable, Category = Cutscene, DisplayName = "Start Cutscene",
		meta = (WorldContext = ContextObject, DefaultToSelf = Target))
	static TOROSYSTEMS_API bool Start(const UObject* ContextObject, const ALevelSequenceActor* Target);

	/** Returns whether the world currently has a cutscene managed by this subsystem. */
	UFUNCTION(BlueprintCallable, Category = Cutscene,
		DisplayName = "Is In Cutscene", meta = (WorldContext = ContextObject))
	[[nodiscard]] static TOROSYSTEMS_API bool IsActive(const UObject* ContextObject);

	/** Registers listeners for subtitle changes. Empty text clears the display. */
	[[nodiscard]] FOnSubtitlesChanged::RegistrationType& OnSubtitlesChanged()
	{
		return OnSubtitlesChangedEvent;
	}

	/** Registers listeners notified once playback has started. */
	[[nodiscard]] FOnCutsceneEvent::RegistrationType& OnCutsceneStarted()
	{
		return OnCutsceneStartedEvent;
	}

	/** Registers listeners notified after a cutscene stops or finishes and its overlay is closed. */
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
	UFUNCTION() void OnSequenceEnded();

	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;
};
