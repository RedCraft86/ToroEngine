// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "ISequencerModule.h"
#include "MovieSceneTrackEditor.h"
#include "Modules/ModuleManager.h"
#include "Templates/UnrealTypeTraits.h"
#include "Utilities/ToroLogging.h"
#include "ToroSequencerSection.h"

class TOROEDITOR_API FToroMovieTrackEditor : public FMovieSceneTrackEditor
{
	static inline TSet<FDelegateHandle> RegisteredEntries;

public:

	FToroMovieTrackEditor(TSharedRef<ISequencer> InSequencer, FText InName)
		: FMovieSceneTrackEditor(InSequencer), DisplayName(MoveTemp(InName))
	{}

	template<typename EditorType>
	static FDelegateHandle Register()
	{
		static_assert(TIsDerivedFrom<EditorType, FToroMovieTrackEditor>::Value,
			"EditorType must derive from FToroMovieTrackEditor");

		static FDelegateHandle Handle;
		if (!RegisteredEntries.Contains(Handle))
		{
			ISequencerModule& Sequencer = FModuleManager::LoadModuleChecked<ISequencerModule>("Sequencer");
			Handle = Sequencer.RegisterTrackEditor(FOnCreateTrackEditor::CreateLambda(
				[](TSharedRef<ISequencer> InSequencer) -> TSharedRef<ISequencerTrackEditor>
				{
					return MakeShared<EditorType>(InSequencer);
				}
			));

			RegisteredEntries.Add(Handle);
		}

		return Handle;
	}

	static void UnregisterAll()
	{
		if (ISequencerModule* Sequencer = FModuleManager::GetModulePtr<ISequencerModule>("Sequencer"))
		{
			for (const FDelegateHandle& Handle : RegisteredEntries)
			{
				Sequencer->UnRegisterTrackEditor(Handle);
			}

			TORO_LOG(Info, TEXT("Unregistered all Sequencer Track Editors."));
		}

		RegisteredEntries.Reset();
	}

protected:

	FText DisplayName;

	virtual void HandleAddTrack() = 0;

	virtual TSharedRef<ISequencerSection> MakeSectionInterface(
		UMovieSceneSection& Section, UMovieSceneTrack&, FGuid) override
	{
		return MakeShared<FToroSequencerSection>(Section, DisplayName);
	}

	virtual void BuildAddTrackMenu(FMenuBuilder& Menu) override
	{
		if (DisplayName.IsEmptyOrWhitespace())
		{
			DisplayName = INVTEXT("<Unknown Track>");
		}

		Menu.AddMenuEntry(DisplayName, FText::Format(INVTEXT("Adds {0}"), DisplayName), FSlateIcon(),
			FUIAction(FExecuteAction::CreateRaw(this, &FToroMovieTrackEditor::HandleAddTrack)));
	}
};
