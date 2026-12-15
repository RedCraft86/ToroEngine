// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserSettings/Registration/UserSettingsRegistry.h"

void FUserSettingSection::Reset()
{
	Entries.Reset();
}

int32 FUserSettingSection::Num() const
{
	return Entries.Num();
}

const FUserSettingMetadata& FUserSettingSection::GetMetadata() const
{
	return Metadata;
}

FUserSettingAction& FUserSettingSection::AddAction(FName Key)
{
	return AddEntry<FUserSettingAction>(Key);
}

FUserSettingAction& FUserSettingSection::AddAction(const FGameplayTag& Key)
{
	checkf(Key.IsValid(), TEXT("Action key is invalid"));
	return AddAction(Key.GetTagName());
}

FUserSettingSlider& FUserSettingSection::AddSlider(FName Key)
{
	return AddEntry<FUserSettingSlider>(Key);
}

FUserSettingSlider& FUserSettingSection::AddSlider(const FGameplayTag& Key)
{
	checkf(Key.IsValid(), TEXT("Slider key is invalid"));
	return AddSlider(Key.GetTagName());
}

void FUserSettingPage::Reset()
{
	Sections.Reset();
}

int32 FUserSettingPage::Num() const
{
	return Sections.Num();
}

const FUserSettingMetadata& FUserSettingPage::GetMetadata() const
{
	return Metadata;
}

FUserSettingSection& FUserSettingPage::EditSection(FName Key, const FText& DisplayName)
{
	checkf(!Key.IsNone(), TEXT("Section key cannot be none"));

	if (const TPair<FName, TUniquePtr<FUserSettingSection>>* FoundSection = Sections.FindByPredicate(
		[Key](const TPair<FName, TUniquePtr<FUserSettingSection>>& Page)
		{
			return Page.Key == Key;
		}))
	{
		if (!DisplayName.IsEmptyOrWhitespace())
		{
			FoundSection->Value->Metadata.DisplayName = DisplayName;
		}
		return *FoundSection->Value;
	}

	TUniquePtr<FUserSettingSection> Section = MakeUnique<FUserSettingSection>(DisplayName.IsEmptyOrWhitespace()
		? FText::FromString(FName::NameToDisplayString(Key.ToString(), false))
		: DisplayName
	);

	FUserSettingSection& Result = *Section;
	Sections.Add({Key, MoveTemp(Section)});
	return Result;
}

FUserSettingSection& FUserSettingPage::EditSection(const FGameplayTag& Key, const FText& DisplayName)
{
	checkf(Key.IsValid(), TEXT("Section key is invalid"));
	return EditSection(Key.GetTagName(), DisplayName);
}

void FUserSettingsRegistry::Reset()
{
	Pages.Reset();
}

int32 FUserSettingsRegistry::Num() const
{
	return Pages.Num();
}

FUserSettingPage& FUserSettingsRegistry::EditPage(FName Key, const FText& DisplayName)
{
	checkf(!Key.IsNone(), TEXT("Page key cannot be none"));

	if (const TPair<FName, TUniquePtr<FUserSettingPage>>* FoundPage = Pages.FindByPredicate(
		[Key](const TPair<FName, TUniquePtr<FUserSettingPage>>& Page)
		{
			return Page.Key == Key;
		}))
	{
		if (!DisplayName.IsEmptyOrWhitespace())
		{
			FoundPage->Value->Metadata.DisplayName = DisplayName;
		}
		return *FoundPage->Value;
	}

	TUniquePtr<FUserSettingPage> Page = MakeUnique<FUserSettingPage>(DisplayName.IsEmptyOrWhitespace()
		? FText::FromString(FName::NameToDisplayString(Key.ToString(), false))
		: DisplayName
	);

	FUserSettingPage& Result = *Page;
	Pages.Add({Key, MoveTemp(Page)});
	return Result;
}

FUserSettingPage& FUserSettingsRegistry::EditPage(const FGameplayTag& Key, const FText& DisplayName)
{
	checkf(Key.IsValid(), TEXT("Page key is invalid"));
	return EditPage(Key.GetTagName(), DisplayName);
}
