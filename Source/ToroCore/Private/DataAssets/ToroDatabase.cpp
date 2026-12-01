// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "DataAssets/ToroDatabase.h"
#if WITH_EDITOR
#include "Misc/DataValidation.h"
#endif

bool UToroDatabase::IsValidDatabase() const
{
	const bool bValidKey = ensureMsgf(RootTag.IsValid(), TEXT("RootTag for %s is invalid."), *GetClass()->GetName());
	const bool bValidStruct = ensureMsgf(IsValid(RootStruct.Get()) && RootStruct->IsChildOf<FToroDatabaseEntry>(),
		TEXT("RootStruct for %s is invalid. It must derive from FToroDatabaseEntry."), *GetClass()->GetName());
	return bValidKey && bValidStruct;
}

bool UToroDatabase::IsValidKey(FGameplayTag Key) const
{
	return RootTag.IsValid()
		&& Key.IsValid()
		&& Key != RootTag
		&& Key.MatchesTag(RootTag);
}

bool UToroDatabase::DoesKeyExist(FGameplayTag Key) const
{
	return IsValidKey(Key) && Entries.Contains(Key);
}

const FInstancedStruct& UToroDatabase::GetValue(FGameplayTag Key) const
{
	if (!IsValidDatabase() || !IsValidKey(Key))
	{
		return EmptyValue;
	}

	const FInstancedStruct* FoundValue = Entries.Find(Key);
	if (!FoundValue || !FoundValue->IsValid() || !FoundValue->GetScriptStruct()->IsChildOf(RootStruct))
	{
		return EmptyValue;
	}

	return *FoundValue;
}

void UToroDatabase::InitDatabase(const FGameplayTag& TagType, const UScriptStruct* StructType)
{
	RootTag = TagType;
	RootStruct = StructType;
	if (!IsValidDatabase())
	{
		RootTag = FGameplayTag::EmptyTag;
		RootStruct = nullptr;
	}
}

#if WITH_EDITOR
#define LOCTEXT_NAMESPACE "ToroCore"
EDataValidationResult UToroDatabase::IsDataValid(FDataValidationContext& Context) const
{
	const EDataValidationResult SuperResult = Super::IsDataValid(Context);

	const bool bValidKey = RootTag.IsValid();
	const bool bValidStruct = IsValid(RootStruct.Get()) && RootStruct->IsChildOf<FToroDatabaseEntry>();
	if (!bValidKey || !bValidStruct)
	{
		if (!bValidKey)
		{
			Context.AddError(LOCTEXT("DatabaseRootTagInvalid", "RootTag is missing or invalid."));
		}
		if (!bValidStruct)
		{
			Context.AddError(LOCTEXT("DatabaseRootStructInvalid",
				"RootStruct is missing or invalid. It must derive from FToroDatabaseEntry."
			));
		}
		return EDataValidationResult::Invalid;
	}

	bool bHasErrors = false;
	for (const TPair<FGameplayTag, FInstancedStruct>& Entry : Entries)
	{
		if (!IsValidKey(Entry.Key))
		{
			bHasErrors = true;
			Context.AddError(FText::Format(LOCTEXT("DatabaseKeyInvalid",
				"Key {0} is not valid in this database. It should be a sub-tag of {1}."),
				FText::FromName(Entry.Key.GetTagName()), FText::FromName(RootTag.GetTagName())
			));
		}

		if (!Entry.Value.IsValid()
			|| !Entry.Value.GetScriptStruct()->IsChildOf(RootStruct)
			|| !Entry.Value.GetPtr<FToroDatabaseEntry>())
		{
			bHasErrors = true;
			Context.AddError(FText::Format(LOCTEXT("DatabaseValueInvalid",
				"Key {0} has an invalid value in this database. Its struct type must be {1} or a descendant."),
				FText::FromName(Entry.Key.GetTagName()), FText::FromName(RootStruct->GetFName())
			));
		}
		else if (!Entry.Value.Get<FToroDatabaseEntry>().IsValid())
		{
			bHasErrors = true;
			Context.AddError(FText::Format(
				LOCTEXT("DatabaseDataInvalid", "Key {0} has invalid payload data in this database."),
				FText::FromName(Entry.Key.GetTagName())
			));
		}
	}

	return bHasErrors ? EDataValidationResult::Invalid : SuperResult;
}

void UToroDatabase::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	if (PropertyChangedEvent.GetMemberPropertyName() == GET_MEMBER_NAME_CHECKED(UToroDatabase, Entries)
		&& RootStruct && RootStruct->IsChildOf<FToroDatabaseEntry>())
	{
		for (TPair<FGameplayTag, FInstancedStruct>& Entry : Entries)
		{
			if (!Entry.Value.IsValid())
			{
				Entry.Value.InitializeAs(RootStruct);
			}
		}
	}

	Super::PostEditChangeProperty(PropertyChangedEvent);
}
#undef LOCTEXT_NAMESPACE
#endif