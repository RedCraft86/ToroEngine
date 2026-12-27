// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "EntitySystem/TrackInstance/MovieSceneTrackInstance.h"
#include "SubtitleMovieInstance.generated.h"

class UCutsceneSubsystem;

UCLASS(MinimalAPI, NotBlueprintable, NotBlueprintType)
class USubtitleMovieInstance final : public UMovieSceneTrackInstance
{
	GENERATED_BODY()

	TWeakObjectPtr<UCutsceneSubsystem> CutsceneSubsystem;
	UCutsceneSubsystem* GetCutsceneSubsystem(const UObject* Context);

	virtual void OnInputAdded(const FMovieSceneTrackInstanceInput& Input) override;
	virtual void OnInputRemoved(const FMovieSceneTrackInstanceInput& Input) override;
	virtual void OnDestroyed() override;
};
