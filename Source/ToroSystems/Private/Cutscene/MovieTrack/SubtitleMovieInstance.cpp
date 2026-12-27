// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Cutscene/MovieTrack/SubtitleMovieInstance.h"
#include "Cutscene/MovieTrack/SubtitleMovieSection.h"
#include "Cutscene/CutsceneSubsystem.h"
#include "Utilities/ToroUtilities.h"

using namespace UE::MovieScene;

UCutsceneSubsystem* USubtitleMovieInstance::GetCutsceneSubsystem(const UObject* Context)
{
	if (CutsceneSubsystem.IsValid())
	{
		return CutsceneSubsystem.Get();
	}

	const UWorld* World = ToroEngine::GetWorld(Context);
	CutsceneSubsystem = IsValid(World) ? World->GetSubsystem<UCutsceneSubsystem>() : nullptr;
	return CutsceneSubsystem.Get();
}

void USubtitleMovieInstance::OnInputAdded(const FMovieSceneTrackInstanceInput& Input)
{
	const USubtitleMovieSection* Section = Cast<USubtitleMovieSection>(Input.Section);
	if (!IsValid(Section))
	{
		return;
	}

	const FSequenceInstance& Sequence = GetLinker()->GetInstanceRegistry()->GetInstance(Input.InstanceHandle);
	if (UCutsceneSubsystem* Subsystem = GetCutsceneSubsystem(Sequence.GetSharedPlaybackState()->GetPlaybackContext()))
	{
		Subsystem->PushSubtitle(Section);
	}
}

void USubtitleMovieInstance::OnInputRemoved(const FMovieSceneTrackInstanceInput& Input)
{
	const USubtitleMovieSection* Section = Cast<USubtitleMovieSection>(Input.Section);
	if (!IsValid(Section))
	{
		return;
	}

	if (UCutsceneSubsystem* Subsystem = CutsceneSubsystem.Get())
	{
		Subsystem->PullSubtitle(Section);
	}
}

void USubtitleMovieInstance::OnDestroyed()
{
	for (const FMovieSceneTrackInstanceInput& Input : GetInputs())
	{
		OnInputRemoved(Input);
	}
}
