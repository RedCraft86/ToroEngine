// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "ISequencerSection.h"

class TOROEDITOR_API FToroSequencerSection : public FSequencerSection
{
public:

	FToroSequencerSection(UMovieSceneSection& InSection, FText InName)
		: FSequencerSection(InSection), DisplayName(MoveTemp(InName))
	{}

	virtual FText GetSectionTitle() const override
	{
		return DisplayName;
	}

private:

	FText DisplayName;
};
