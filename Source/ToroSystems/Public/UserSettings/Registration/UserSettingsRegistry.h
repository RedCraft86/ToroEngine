// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Templates/UniquePtr.h"
#include "UserSettingMetadata.h"
#include "GameplayTagContainer.h"
#include "EntryTypes/UserSettingEntry.h"
#include "EntryTypes/UserSettingAction.h"
#include "EntryTypes/UserSettingSlider.h"
#include "EntryTypes/UserSettingPicker.h"

/**
 * Owns the setting entries displayed together under one heading.
 * Entry keys must be non-empty and unique within the section.
 */
class TOROSYSTEMS_API FUserSettingSection final
{
	friend class FUserSettingPage;

	FUserSettingMetadata Metadata;
	TArray<TUniquePtr<FUserSettingEntry>> Entries;

	template<typename EntryType>
	EntryType& AddEntry(FName Key)
	{
		checkf(!Key.IsNone(), TEXT("Entry key cannot be none"));

		checkf(!Entries.ContainsByPredicate([Key](const TUniquePtr<FUserSettingEntry>& Entry)
		{
			return Entry->GetKey() == Key;
		}), TEXT("An entry is already defined for key %s"), *Key.ToString());

		TUniquePtr<EntryType> Entry = MakeUnique<EntryType>(Key);
		EntryType& Result = *Entry;
		Entries.Add(MoveTemp(Entry));
		return Result;
	}

public:

	FUserSettingSection() = delete;
	FUserSettingSection(const FUserSettingSection&) = delete;
	FUserSettingSection& operator=(const FUserSettingSection&) = delete;

	explicit FUserSettingSection(const FText& InDisplayName)
	{
		Metadata.DisplayName = InDisplayName;
		Metadata.Type = EUserSettingEntryType::Category;
	}

	/** Returns the entry at a zero-based insertion index, or nullptr for an invalid index. */
	[[nodiscard]] const FUserSettingEntry* operator[](int32 Index) const
	{
		return (Entries.IsValidIndex(Index) && Entries[Index].IsValid())
			? Entries[Index].Get() : nullptr;
	}

	/** Sets the explanatory text for this section. */
	FUserSettingSection& Description(FText Text)
	{
		Metadata.Description = MoveTemp(Text);
		return *this;
	}

	/** Sets the impact level for this section. */
	FUserSettingSection& Impact(EUserSettingImpact::Type Impact)
	{
		Metadata.Impact = Impact;
		return *this;
	}

	/** Removes all entries, invalidating references to the removed objects. */
	void Reset();

	/** Returns the number of entries. */
	[[nodiscard]] int32 Num() const;

	/** Returns the presentation metadata owned by this container. */
	[[nodiscard]] const FUserSettingMetadata& GetMetadata() const;

	/** Adds an action under a new key and returns it for configuration. */
	[[nodiscard]] FUserSettingAction& AddAction(FName Key);

	/** Adds an action using the name of a valid gameplay tag as its key. */
	[[nodiscard]] FUserSettingAction& AddAction(const FGameplayTag& Key);

	/** Adds a slider under a new key and returns it for configuration. */
	[[nodiscard]] FUserSettingSlider& AddSlider(FName Key);

	/** Adds a slider using the name of a valid gameplay tag as its key. */
	[[nodiscard]] FUserSettingSlider& AddSlider(const FGameplayTag& Key);

	/** Adds a picker under a new key and returns it for configuration. */
	template<typename T>
	[[nodiscard]] TUserSettingPicker<T>& AddPicker(FName Key)
	{
		return AddEntry<TUserSettingPicker<T>>(Key);
	}

	/** Adds a picker using the name of a valid gameplay tag as its key. */
	template<typename T>
	[[nodiscard]] TUserSettingPicker<T>& AddPicker(const FGameplayTag& Key)
	{
		checkf(Key.IsValid(), TEXT("Picker key is invalid"));
		return AddPicker<T>(Key.GetTagName());
	}
};

/**
 * Owns the sections displayed together on a settings page.
 * Section keys identify sections within this page.
 */
class TOROSYSTEMS_API FUserSettingPage final
{
	friend class FUserSettingsRegistry;

	FUserSettingMetadata Metadata;
	TArray<TPair<FName, TUniquePtr<FUserSettingSection>>> Sections;

public:

	FUserSettingPage() = delete;
	FUserSettingPage(const FUserSettingPage&) = delete;
	FUserSettingPage& operator=(const FUserSettingPage&) = delete;

	explicit FUserSettingPage(const FText& InDisplayName)
	{
		Metadata.DisplayName = InDisplayName;
		Metadata.Type = EUserSettingEntryType::Category;
	}

	/** Returns the section at a zero-based insertion index, or nullptr for an invalid index. */
	[[nodiscard]] const FUserSettingSection* operator[](int32 Index) const
	{
		return (Sections.IsValidIndex(Index) && Sections[Index].Value.IsValid())
			? Sections[Index].Value.Get() : nullptr;
	}

	/** Sets the explanatory text for this page. */
	FUserSettingPage& Description(FText Text)
	{
		Metadata.Description = MoveTemp(Text);
		return *this;
	}

	/** Sets the impact level for this page. */
	FUserSettingPage& Impact(EUserSettingImpact::Type Impact)
	{
		Metadata.Impact = Impact;
		return *this;
	}

	/** Removes all sections and their contents, invalidating references to the removed objects. */
	void Reset();

	/** Returns the number of sections. */
	[[nodiscard]] int32 Num() const;

	/** Returns the presentation metadata owned by this container. */
	[[nodiscard]] const FUserSettingMetadata& GetMetadata() const;

	/**
	 * Returns the section for a non-empty key, creating it if needed. Blank display text
	 * preserves an existing label or derives a new label from the key on creation.
	 */
	[[nodiscard]] FUserSettingSection& EditSection(FName Key, const FText& DisplayName);

	/** Edits the section using the name of a valid gameplay tag as its key. */
	[[nodiscard]] FUserSettingSection& EditSection(const FGameplayTag& Key, const FText& DisplayName);
};

/**
 * Owns the pages used to build a settings interface.
 * Page keys identify pages within the registry.
 */
class TOROSYSTEMS_API FUserSettingsRegistry final
{
	TArray<TPair<FName, TUniquePtr<FUserSettingPage>>> Pages;

public:

	FUserSettingsRegistry() = default;
	FUserSettingsRegistry(const FUserSettingsRegistry&) = delete;
	FUserSettingsRegistry& operator=(const FUserSettingsRegistry&) = delete;

	/** Returns the page at a zero-based insertion index, or nullptr for an invalid index. */
	[[nodiscard]] const FUserSettingPage* operator[](int32 Index) const
	{
		return (Pages.IsValidIndex(Index) && Pages[Index].Value.IsValid())
			? Pages[Index].Value.Get() : nullptr;
	}

	/** Removes all pages and their contents, invalidating references to the removed objects. */
	void Reset();

	/** Returns the number of pages. */
	[[nodiscard]] int32 Num() const;

	/**
	 * Returns the page for a non-empty key, creating it if needed. Blank display text
	 * preserves an existing label or derives a new label from the key on creation.
	 */
	[[nodiscard]] FUserSettingPage& EditPage(FName Key, const FText& DisplayName);

	/** Edits the page using the name of a valid gameplay tag as its key. */
	[[nodiscard]] FUserSettingPage& EditPage(const FGameplayTag& Key, const FText& DisplayName);
};
