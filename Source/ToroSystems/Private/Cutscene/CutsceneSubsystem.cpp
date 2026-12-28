// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Cutscene/CutsceneSubsystem.h"
#include "Cutscene/MovieTrack/SubtitleMovieSection.h"
#include "Cutscene/ToroCutsceneWidget.h"
#include "Utilities/ToroUtilities.h"
#include "LevelSequencePlayer.h"
#include "LevelSequenceActor.h"

bool UCutsceneSubsystem::Start(const ALevelSequenceActor* Target)
{
	if (!IsValid(Target))
	{
		return false;
	}

	const UWorld* World = Target->GetWorld();
	UCutsceneSubsystem* Subsystem = IsValid(World) ? World->GetSubsystem<UCutsceneSubsystem>() : nullptr;
	if (!IsValid(Subsystem) || Subsystem->CutsceneActor.IsValid())
	{
		return false;
	}

	UToroCutsceneWidget* Widget = UToroCutsceneWidget::Push(World);
	if (!IsValid(Widget))
	{
		return false;
	}

	if (!Subsystem->StartCutscene(Target))
	{
		Widget->DeactivateWidget();
		return false;
	}

	Subsystem->CutsceneWidget = Widget;
	return true;
}

bool UCutsceneSubsystem::IsActive(const UObject* ContextObject)
{
	const UWorld* World = ToroEngine::GetWorld(ContextObject);
	const UCutsceneSubsystem* Subsystem = IsValid(World) ? World->GetSubsystem<UCutsceneSubsystem>() : nullptr;
	return IsValid(Subsystem) && Subsystem->CutsceneActor.IsValid();
}

bool UCutsceneSubsystem::IsSkippable() const
{
	if (!CutsceneActor.IsValid() || CutsceneActor->ActorHasTag(TEXT("NonSkippable")))
	{
		return false;
	}

	const ULevelSequencePlayer* Player = CutsceneActor->GetSequencePlayer();
	return IsValid(Player) && Player->IsPlaying()
		&& Player->GetEndTime().AsSeconds() - Player->GetCurrentTime().AsSeconds() > 2.0;
}

void UCutsceneSubsystem::SkipCutscene() const
{
	if (ULevelSequencePlayer* Player = CutsceneActor.IsValid() ? CutsceneActor->GetSequencePlayer() : nullptr)
	{
		const double End = Player->GetEndTime().AsSeconds();
		if (End - Player->GetCurrentTime().AsSeconds() > 2.0)
		{
			Player->SetPlaybackPosition(FMovieSceneSequencePlaybackParams(
				static_cast<float>(End - 1.0), EUpdatePositionMethod::Play));
		}
	}
}

bool UCutsceneSubsystem::StartCutscene(const ALevelSequenceActor* Target)
{
	if (CutsceneActor.IsValid() || !IsValid(Target))
	{
		return false;
	}

	CutsceneActor = Target;
	if (ULevelSequencePlayer* Player = CutsceneActor->GetSequencePlayer())
	{
		Player->OnNativeFinished.BindUObject(this, &UCutsceneSubsystem::OnSequenceEnded);
		if (Player->GetEndTime().AsSeconds() - Player->GetStartTime().AsSeconds() < 5.0f)
		{
			return false;
		}

		Player->Play();
		if (Player->IsPlaying())
		{
			OnCutsceneStartedEvent.Broadcast();
			return true;
		}
	}

	return false;
}

void UCutsceneSubsystem::PushSubtitle(const USubtitleMovieSection* InSection)
{
	if (SubtitleSection != InSection)
	{
		SubtitleSection = InSection;
		OnSubtitlesChangedEvent.Broadcast(InSection->Line);
	}
}

void UCutsceneSubsystem::PullSubtitle(const USubtitleMovieSection* InSection)
{
	UE_LOG(LogTemp, Warning, TEXT("Pulling: %s, Existing: %s"),
		*GetNameSafe(InSection), *GetNameSafe(SubtitleSection.Get()))
	if (SubtitleSection == InSection)
	{
		SubtitleSection.Reset();
		OnSubtitlesChangedEvent.Broadcast(FText::GetEmpty());
	}
}

void UCutsceneSubsystem::OnSequenceEnded()
{
	if (ULevelSequencePlayer* Player = CutsceneActor->GetSequencePlayer())
	{
		Player->OnNativeFinished.Unbind();
	}
	CutsceneActor.Reset();

	if (CutsceneWidget.IsValid())
	{
		CutsceneWidget->DeactivateWidget();
	}
	CutsceneWidget.Reset();

	OnCutsceneEndedEvent.Broadcast();
}

bool UCutsceneSubsystem::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	return WorldType == EWorldType::Game || WorldType == EWorldType::PIE;
}
