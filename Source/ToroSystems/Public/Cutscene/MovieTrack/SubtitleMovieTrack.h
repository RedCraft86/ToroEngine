// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "MovieSceneNameableTrack.h"
#include "SubtitleMovieTrack.generated.h"

UCLASS(NotBlueprintable, NotBlueprintType)
class TOROSYSTEMS_API USubtitleMovieTrack final : public UMovieSceneNameableTrack
{
	GENERATED_BODY()
	
public:

	virtual FText GetDefaultDisplayName() const override;
	virtual bool SupportsType(TSubclassOf<UMovieSceneSection> Class) const override;
	virtual UMovieSceneSection* CreateNewSection() override;

	virtual const TArray<UMovieSceneSection*>& GetAllSections() const override;
	virtual bool HasSection(const UMovieSceneSection& Section) const override;
	virtual void AddSection(UMovieSceneSection& Section) override;
	virtual void RemoveSection(UMovieSceneSection& Section) override;
	virtual void RemoveSectionAt(int32 Index) override;
	virtual bool IsEmpty() const override;

private:

	UPROPERTY()
	TArray<TObjectPtr<UMovieSceneSection>> Sections;
};
