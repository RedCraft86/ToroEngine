// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Cutscene/MovieTrack/SubtitleMovieSection.h"
#include "Cutscene/MovieTrack/SubtitleMovieTrack.h"
#include "MovieTrack/ToroMovieTrackEditor.h"

class FSubtitleMovieTrackEditor final : public FToroMovieTrackEditor
{
	class FTrackSection final : public FToroSequencerSection
	{
	public:

		FTrackSection(UMovieSceneSection& InSection)
			: FToroSequencerSection(InSection, FText::GetEmpty())
		{}

	private:

		virtual FText GetSectionTitle() const override
		{
			const FText Result = GetSectionToolTip();
			return FText::FromString(Result.ToString().Replace(TEXT("\n"), TEXT(" ")));
		}

		virtual FText GetSectionToolTip() const override
		{
			const USubtitleMovieSection* Section = Cast<USubtitleMovieSection>(WeakSection.Get());
			return IsValid(Section) ? Section->Line.Text : FText::GetEmpty();
		}
	};

public:

	FSubtitleMovieTrackEditor(const TSharedRef<ISequencer>& InSequencer)
		: FToroMovieTrackEditor(InSequencer, INVTEXT("Subtitle Track"))
	{}

private:

	virtual bool SupportsType(TSubclassOf<UMovieSceneTrack> TrackClass) const override
	{
		return TrackClass == USubtitleMovieTrack::StaticClass();
	}

	virtual TSharedRef<ISequencerSection> MakeSectionInterface(
		UMovieSceneSection& Section, UMovieSceneTrack&, FGuid) override
	{
		return MakeShared<FTrackSection>(Section);
	}

	virtual void HandleAddTrack() override
	{
		UMovieScene* MovieScene = GetFocusedMovieScene();
		if (!MovieScene || MovieScene->IsReadOnly())
		{
			return;
		}

		USubtitleMovieTrack* Track = MovieScene->AddTrack<USubtitleMovieTrack>();
		UMovieSceneSection* Section = Track->CreateNewSection();
		Section->SetRange(MovieScene->GetPlaybackRange());
		Track->AddSection(*Section);

		GetSequencer()->NotifyMovieSceneDataChanged(EMovieSceneDataChangeType::MovieSceneStructureItemAdded);
	}
};
