// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Character/CharacterDatabase.h"
#include "Character/CharacterTags.h"
#include "DataAssets/ToroDatabaseSubsystem.h"

const FToroCharacterEntry* FToroCharacterEntry::Get(const UObject* Context, const FGameplayTag& Key)
{
	return UToroDatabaseSubsystem::GetData<FToroCharacterEntry>(Context, Key);
}

bool FToroCharacterEntry::IsValid() const
{
	return !DisplayName.IsEmptyOrWhitespace();
}

UCharacterDatabase::UCharacterDatabase()
{
	InitDatabase(CharacterTags::Base, FToroCharacterEntry::StaticStruct());
}
