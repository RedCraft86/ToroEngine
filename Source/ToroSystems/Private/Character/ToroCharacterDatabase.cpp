// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Character/ToroCharacterDatabase.h"
#include "Character/ToroCharacterTags.h"
#include "DataAssets/ToroDatabaseSubsystem.h"

const FToroCharacterEntry* FToroCharacterEntry::Get(const UObject* Context, const FGameplayTag& Key)
{
	return UToroDatabaseSubsystem::GetData<FToroCharacterEntry>(Context, Key);
}

bool FToroCharacterEntry::IsValid() const
{
	return !DisplayName.IsEmptyOrWhitespace();
}

UToroCharacterDatabase::UToroCharacterDatabase()
{
	InitDatabase(ToroCharacterTags::Base, FToroCharacterEntry::StaticStruct());
}
