// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Serialization/Archive.h"
#include "StructUtils/InstancedStruct.h"
#include "SaveGameRecords.generated.h"

class AActor;

/** Outcome of saving or restoring a record. */
UENUM(BlueprintType)
enum class ESaveGameRecordResult : uint8
{
	/** The operation completed without reported failures. */
	Success,

	/** The actor payload succeeded, but one or more behaviors were skipped or failed. */
	Partial,

	/** The primary payload could not be saved or restored. Object loads may have applied some fields. */
	Failed
};

/** Owns the serialized bytes for a save record. */
template<typename T>
class TOROSYSTEMS_API FSaveGameRecordBase
{
protected:

	TArray<uint8> Binary;

	virtual ESaveGameRecordResult Push(T& Target) = 0;
	virtual ESaveGameRecordResult Pull(T& Target) const = 0;

public:

	virtual ~FSaveGameRecordBase() = default;

	/** Borrows the primary payload bytes. Actor behavior records are stored separately. */
	[[nodiscard]] FORCEINLINE const TArray<uint8>& operator*() const
	{
		return Binary;
	}

	/** Discards the stored snapshot. */
	virtual void Reset()
	{
		Binary.Reset();
	}
};

/** Saves a reflected struct's type and SaveGame fields. */
class TOROSYSTEMS_API FDataSaveRecord final : public FSaveGameRecordBase<FInstancedStruct>
{
	virtual ESaveGameRecordResult Push(FInstancedStruct& Target) override;
	virtual ESaveGameRecordResult Pull(FInstancedStruct& Target) const override;

public:

	FORCEINLINE friend FArchive& operator<<(FArchive& Ar, FDataSaveRecord& Data)
	{
		return Ar << Data.Binary;
	}

	/** Saves the supplied struct. A failed write preserves the previous snapshot. */
	template<typename T>
	ESaveGameRecordResult Push(T& Target)
	{
		static_assert(TModels<CStaticStructProvider, T>::Value,
			"T must be an unreal-reflected USTRUCT");

		FInstancedStruct Data;
		Data.InitializeAs<T>(Target);
		return Push(Data);
	}

	/** Restores a compatible struct. A failed read leaves Target unchanged. */
	template<typename T>
	ESaveGameRecordResult Pull(T& Target)
	{
		static_assert(TModels<CStaticStructProvider, T>::Value,
			"T must be an unreal-reflected USTRUCT");

		FInstancedStruct Data;
		if (Pull(Data) != ESaveGameRecordResult::Failed && Data.IsValid())
		{
			if (const T* Value = Data.GetPtr<T>())
			{
				Target = *Value;
				return ESaveGameRecordResult::Success;
			}
		}

		return ESaveGameRecordResult::Failed;
	}
};

/** Saves and restores the SaveGame properties of an existing object. */
class TOROSYSTEMS_API FObjectSaveRecord final : public FSaveGameRecordBase<UObject>
{
public:

	FORCEINLINE friend FArchive& operator<<(FArchive& Ar, FObjectSaveRecord& Data)
	{
		return Ar << Data.Binary;
	}

	virtual ESaveGameRecordResult Push(UObject& Target) override;
	virtual ESaveGameRecordResult Pull(UObject& Target) const override;
};

/** Saves and restores an actor and its eligible behaviors, matched on restore by behavior GUID. */
class TOROSYSTEMS_API FActorSaveRecord final : public FSaveGameRecordBase<AActor>
{
	TMap<FGuid, FObjectSaveRecord> Behaviors;

public:

	FORCEINLINE friend FArchive& operator<<(FArchive& Ar, FActorSaveRecord& Data)
	{
		return Ar << Data.Binary << Data.Behaviors;
	}

	virtual void Reset() override
	{
		FSaveGameRecordBase::Reset();
		Behaviors.Reset();
	}

	virtual ESaveGameRecordResult Push(AActor& Target) override;
	virtual ESaveGameRecordResult Pull(AActor& Target) const override;
};
