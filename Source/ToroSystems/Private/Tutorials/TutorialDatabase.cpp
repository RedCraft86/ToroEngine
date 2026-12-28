// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Tutorials/TutorialDatabase.h"
#include "Tutorials/TutorialTags.h"
#include "DataAssets/ToroDatabaseSubsystem.h"

const FTutorialEntry* FTutorialEntry::Get(const UObject* Context, const FGameplayTag& Key)
{
	return UToroDatabaseSubsystem::GetData<FTutorialEntry>(Context, Key);
}

bool FTutorialEntry::IsValid() const
{
	return !DisplayName.IsEmptyOrWhitespace() && (!Image.IsNull() || !Description.Text.IsEmptyOrWhitespace());
}

UTutorialDatabase::UTutorialDatabase()
{
	InitDatabase(TutorialTags::Base, FTutorialEntry::StaticStruct());
}
