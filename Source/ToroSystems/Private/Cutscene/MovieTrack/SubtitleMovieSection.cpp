// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Cutscene/MovieTrack/SubtitleMovieSection.h"
#include "Cutscene/MovieTrack/SubtitleMovieInstance.h"
#include "EntitySystem/BuiltInComponentTypes.h"

void USubtitleMovieSection::ImportEntityImpl(UMovieSceneEntitySystemLinker*,
	const FEntityImportParams&, FImportedEntity* OutImportedEntity)
{
	const UE::MovieScene::FBuiltInComponentTypes* Components = UE::MovieScene::FBuiltInComponentTypes::Get();
	const FMovieSceneTrackInstanceComponent Instance {
		this,
		USubtitleMovieInstance::StaticClass()
	};

	OutImportedEntity->AddBuilder(UE::MovieScene::FEntityBuilder()
		.AddTag(Components->Tags.Root) // root track, no object binding
		.Add(Components->TrackInstance, Instance));
}
