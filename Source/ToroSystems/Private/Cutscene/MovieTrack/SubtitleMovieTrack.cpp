// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Cutscene/MovieTrack/SubtitleMovieTrack.h"
#include "Cutscene/MovieTrack/SubtitleMovieSection.h"

FText USubtitleMovieTrack::GetDefaultDisplayName() const
{
	return INVTEXT("Subtitle Track");
}

bool USubtitleMovieTrack::SupportsType(TSubclassOf<UMovieSceneSection> Class) const
{
	return Class == USubtitleMovieSection::StaticClass();
}

UMovieSceneSection* USubtitleMovieTrack::CreateNewSection()
{
	return NewObject<USubtitleMovieSection>(this, NAME_None, RF_Transactional);
}

const TArray<UMovieSceneSection*>& USubtitleMovieTrack::GetAllSections() const
{
	return ObjectPtrDecay(Sections);
}

bool USubtitleMovieTrack::HasSection(const UMovieSceneSection& Section) const
{
	return Sections.Contains(&Section);
}

void USubtitleMovieTrack::AddSection(UMovieSceneSection& Section)
{
	Sections.Add(&Section);
}

void USubtitleMovieTrack::RemoveSection(UMovieSceneSection& Section)
{
	Sections.Remove(&Section);
}

void USubtitleMovieTrack::RemoveSectionAt(int32 Index)
{
	Sections.RemoveAt(Index);
}

bool USubtitleMovieTrack::IsEmpty() const
{
	return Sections.IsEmpty();
}
