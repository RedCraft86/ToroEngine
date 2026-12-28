// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Tutorials/TutorialSubsystem.h"
#include "Tutorials/TutorialDatabase.h"
#include "Tutorials/ToroTutorialWidget.h"
#include "Tutorials/TutorialTags.h"
#include "SaveSystem/SaveGameSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "Utilities/ToroLogging.h"
#include "Engine/GameInstance.h"

bool UTutorialSubsystem::Show(const UObject* ContextObject, FGameplayTag Key)
{
	const UGameInstance* GI = UGameplayStatics::GetGameInstance(ContextObject);
	UTutorialSubsystem* Subsystem = IsValid(GI) ? GI->GetSubsystem<UTutorialSubsystem>() : nullptr;
	if (!IsValid(Subsystem))
	{
		return false;
	}

	if (Subsystem->ShowTutorial(Key))
	{
		Subsystem->FocusedTutorial = Key;
		UToroTutorialWidget::Push(ContextObject);
		return true;
	}

	return false;
}

FGameplayTag UTutorialSubsystem::GetFocusedTutorial()
{
	const FGameplayTag Tutorial = FocusedTutorial;
	FocusedTutorial = FGameplayTag::EmptyTag;
	return Tutorial;
}

TArray<FGameplayTag> UTutorialSubsystem::GetUnlockedTutorials()
{
	if (!SaveSystem.IsValid())
	{
		SaveSystem = USaveGameSubsystem::Get(this);
	}
	if (!SaveSystem.IsValid())
	{
		return {};
	}

	TArray<FGameplayTag> Flags;
	const FGlobalSaveContainer& Global = SaveSystem->GetGlobal();
	for (const FGameplayTag& Tag : Global.AccessFlags())
	{
		if (TutorialTags::IsValid(Tag))
		{
			Flags.Add(Tag);
		}
	}

	Flags.Sort([](const FGameplayTag& A, const FGameplayTag& B)
	{
		return A.ToString().Compare(B.ToString()) < 0;
	});

	return Flags;
}

bool UTutorialSubsystem::ShowTutorial(const FGameplayTag& Key)
{
	if (!SaveSystem.IsValid())
	{
		SaveSystem = USaveGameSubsystem::Get(this);
	}
	if (!SaveSystem.IsValid() || !TutorialTags::IsValid(Key))
	{
		return false;
	}

	FGlobalSaveContainer& Global = SaveSystem->GetGlobal();
	if (Global.HasFlag(Key))
	{
		return false;
	}

	const FTutorialEntry* Entry = FTutorialEntry::Get(this, Key);
	if (!Entry || !Entry->IsValid())
	{
		TORO_LOG(Warning, TEXT("Tutorial '%s' has no valid database entry."), *Key.ToString());
		return false;
	}

	Global.AddFlag(Key);
	SaveSystem->SaveGlobal();
	return true;
}
