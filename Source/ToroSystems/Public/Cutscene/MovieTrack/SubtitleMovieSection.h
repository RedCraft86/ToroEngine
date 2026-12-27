// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "MovieSceneSection.h"
#include "DataTypes/ToroText.h"
#include "EntitySystem/IMovieSceneEntityProvider.h"
#include "SubtitleMovieSection.generated.h"

UCLASS(MinimalAPI, NotBlueprintable, NotBlueprintType)
class USubtitleMovieSection final : public UMovieSceneSection, public IMovieSceneEntityProvider
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, Category = SubtitleTrack)
	FToroText Line;

private:

	virtual void ImportEntityImpl(UMovieSceneEntitySystemLinker* EntityLinker,
		const FEntityImportParams& Params, FImportedEntity* OutImportedEntity) override;
};
