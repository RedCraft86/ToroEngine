// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "SaveGameRecords.h"
#include "Misc/DateTime.h"
#include "Misc/Optional.h"
#include "Templates/Function.h"
#include "Templates/SharedPointer.h"
#include "GameplayTagContainer.h"
#include "DataTypes/ToroIdentity.h"
#include "SaveGameContainers.generated.h"

class FJsonObject;

/** Outcome of reading, writing, or deleting a save file. */
UENUM(BlueprintType)
enum class ESaveGameIOResult : uint8
{
	Success,
	SchemaMismatch,
	MissingFile,
	ReadFailed,
	WriteFailed,
	DeleteFailed,
	SerializeFailed,
	CompressionFailed,
	InvalidHeader,
	InvalidSlot,
	Unknown
};

/**
 * Stores flags, the active slot number, and custom JSON metadata shared across save slots.
 * Call Save to persist changes to disk or Load to read them back into this container.
 */
class TOROSYSTEMS_API FGlobalSaveContainer final
{
	uint8 LastSlot = 0;
	TSet<FGameplayTag> Flags;
	TSharedPtr<FJsonObject> HeaderData;

public:

	/** File format version expected by this container. */
	static constexpr int32 Schema = 0;

	FGlobalSaveContainer();

	/** Sets the active slot number without opening the slot file. Returns false for slot 0. */
	bool SetActiveSlot(uint8 Slot);

	/** Returns the active slot number, or an unset value if no slot is selected. */
	[[nodiscard]] TOptional<uint8> GetActiveSlot() const;

	/** Returns a read-only version of the flags set. */
	const TSet<FGameplayTag>& AccessFlags() const { return Flags; }

	/** Adds a valid flag and returns whether the flag set changed. */
	bool AddFlag(const FGameplayTag& Flag);

	/** Removes a flag and returns whether the flag set changed. */
	bool RemoveFlag(const FGameplayTag& Flag);

	/** Tests whether the exact flag is set. */
	[[nodiscard]] bool HasFlag(const FGameplayTag& Flag) const;

	/** Returns the current JSON header. Reacquire the pointer after Load. */
	[[nodiscard]] const FJsonObject* GetHeader() const;

	/** Returns the path used for the global save file. */
	static FString GetFilePath();

	/**
	 * Writes the global save. WriteHeader can update the current JSON header before serialization.
	 * @note External callers should use USaveGameSubsystem's SaveGlobal function over this.
	 */
	ESaveGameIOResult Save(const TFunction<void(FJsonObject&)>& WriteHeader = nullptr);

	/**
	 * Restores the global save and then calls ReadHeader on success.
	 * A missing file resets the container to its defaults.
	 * @note External callers should use USaveGameSubsystem's LoadGlobal function over this.
	 */
	ESaveGameIOResult Load(const TFunction<void(const FJsonObject&)>& ReadHeader = nullptr);
};

/**
 * Holds flags and records for one save slot. Valid slot numbers are 1 through 255.
 * Reacquire borrowed record pointers after a full load or an insertion into the same record map.
 */
class TOROSYSTEMS_API FSlottedSaveContainer final
{
	TSet<FGameplayTag> Flags;
	TMap<FToroIdentity, FDataSaveRecord> DataRecords;
	TMap<FToroIdentity, FObjectSaveRecord> ObjectRecords;
	TMap<FToroIdentity, FActorSaveRecord> ActorRecords;
	TOptional<FDateTime> LastAccessTime;
	double TotalPlayTime = 0.0;

public:

	/** File format version expected by this container. */
	static constexpr int32 Schema = 0;

	/** JSON field for the last save timestamp in UTC ticks. */
	static inline const FString FIELD_SaveTime = TEXT("LastSaved");

	/** JSON field for accumulated play time in seconds. */
	static inline const FString FIELD_PlayTime = TEXT("TotalPlayed");

	/** Returns a read-only version of the flags set. */
	const TSet<FGameplayTag>& AccessFlags() const { return Flags; }

	/** Adds a valid flag and returns whether the flag set changed. */
	bool AddFlag(const FGameplayTag& Flag);

	/** Removes a flag and returns whether the flag set changed. */
	bool RemoveFlag(const FGameplayTag& Flag);

	/** Tests whether the exact flag is set. */
	[[nodiscard]] bool HasFlag(const FGameplayTag& Flag) const;

	/** Finds or creates a data record. Returns nullptr for an invalid identity or a miss in find-only mode. */
	FDataSaveRecord* GetDataRecord(const FToroIdentity& Identity, bool bFindOnly = false);

	/** Finds or creates an object record. Returns nullptr for an invalid identity or a miss in find-only mode. */
	FObjectSaveRecord* GetObjectRecord(const FToroIdentity& Identity, bool bFindOnly = false);

	/** Finds or creates an actor record. Returns nullptr for an invalid identity or a miss in find-only mode. */
	FActorSaveRecord* GetActorRecord(const FToroIdentity& Identity, bool bFindOnly = false);

	/** Returns the save file path for Slot. */
	static FString GetFilePath(uint8 Slot);

	/** Checks if the slot file exists on disk. Returns false if the file does not exist or the slot is invalid. */
	static bool DoesSlotExist(uint8 Slot);

	/** Deletes the slot file from disk. Returns MissingFile if the slot has no save. */
	static ESaveGameIOResult DeleteSlot(uint8 Slot);

	/**
	 * Writes the flags and records to Slot. WriteHeader can add custom fields to the new JSON header.
	 * @note External callers should use USaveGameSubsystem's SaveSlot function over this.
	 */
	ESaveGameIOResult SaveSlot(uint8 Slot,
		const TFunction<void(FJsonObject&)>& WriteHeader = nullptr);

	/**
	 * Loads Slot and calls ReadHeader on success. The header is valid during the callback.
	 * A header-only read preserves the slot data and playtime timer.
	 * A full load of a missing slot clears the slot data and starts a new playtime interval.
	 * @note External callers should use USaveGameSubsystem's LoadSlot or LoadSlotHeader functions over this.
	 */
	ESaveGameIOResult LoadSlot(uint8 Slot, bool bOnlyHeader = false,
		const TFunction<void(const FJsonObject&)>& ReadHeader = nullptr);
};
