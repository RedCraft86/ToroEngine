// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "SaveSystem/SaveGameRecords.h"
#include "SaveSystem/SaveSerializeInterface.h"
#include "Serialization/NameAsStringProxyArchive.h"
#include "Serialization/MemoryReader.h"
#include "Serialization/MemoryWriter.h"
#include "Behaviors/ActorBehaviorBase.h"
#include "Utilities/ToroLogging.h"
#include "GameFramework/Actor.h"

#define UOBJECT_SERIALIZE_ERROR() \
	SetError(); \
	TORO_LOG(Error, TEXT("Serializing object pointers is unsupported. Use Obj->SerializeScriptProperties(Ar)")); \
	return *this;

struct FSaveGameProxyArchive final : FNameAsStringProxyArchive
{
	FSaveGameProxyArchive(FArchive& Ar) : FNameAsStringProxyArchive(Ar)
	{
		ArIsSaveGame = true; // Serialize only properties marked by the SaveGame specifier
		ArNoDelta = true; // Save all properties, even if they are unchanged from CDO
	}

	virtual FArchive& operator<<(FSoftObjectPath& Value) override
	{
		FString Path;
		if (IsSaving())
		{
			Path = Value.ToString();
		}

		*this << Path;

		if (IsLoading() && !IsError())
		{
			Value.SetPath(Path);
		}

		return *this;
	}

	virtual FArchive& operator<<(FSoftObjectPtr& Value) override
	{
		FSoftObjectPath Path;
		if (IsSaving())
		{
			Path = Value.ToSoftObjectPath();
		}

		*this << Path;

		if (IsLoading() && !IsError())
		{
			Value = FSoftObjectPtr(Path);
		}

		return *this;
	}

	virtual FArchive& operator<<(FWeakObjectPtr& Obj) override
	{
		UOBJECT_SERIALIZE_ERROR();
	}

	virtual FArchive& operator<<(FObjectPtr& Obj) override
	{
		UOBJECT_SERIALIZE_ERROR();
	}

	virtual FArchive& operator<<(UObject*& Obj) override
	{
		UOBJECT_SERIALIZE_ERROR();
	}
};
#undef UOBJECT_SERIALIZE_ERROR

namespace
{
	bool SerializeObject(FSaveGameProxyArchive& Archive, UObject* Target)
	{
		if (IsValid(Target))
		{
			ISaveSerializeInterface::PreSerialize(Target, false);
			if (!IsValid(Target))
			{
				TORO_LOG(Error, TEXT("Cannot serialize a target invalidated by its PreSerialize event"));
				return false;
			}

			Target->SerializeScriptProperties(Archive);
			ISaveSerializeInterface::PostSerialize(Target, false);
			if (Archive.IsError())
			{
				TORO_LOG(Error, TEXT("Failed to serialize target %s"), *GetNameSafe(Target));
				return false;
			}

			return true;
		}

		TORO_LOG(Error, TEXT("Cannot serialize an invalid target"));
		return false;
	}

	bool DeserializeObject(FSaveGameProxyArchive& Archive, UObject* Target)
	{
		if (IsValid(Target))
		{
			ISaveSerializeInterface::PreSerialize(Target, true);
			if (!IsValid(Target))
			{
				TORO_LOG(Error, TEXT("Cannot deserialize a target invalidated by its PreSerialize event"));
				return false;
			}

			Target->SerializeScriptProperties(Archive);
			ISaveSerializeInterface::PostSerialize(Target, true);
			if (Archive.IsError())
			{
				TORO_LOG(Error, TEXT("Failed to deserialize target %s"), *GetNameSafe(Target));
				return false;
			}

			return true;
		}

		TORO_LOG(Error, TEXT("Cannot deserialize an invalid target"));
		return false;
	}
}

ESaveGameRecordResult FDataSaveRecord::Push(FInstancedStruct& Target)
{
	if (!Target.IsValid())
	{
		TORO_LOG(Error, TEXT("Cannot serialize an invalid struct"));
		return ESaveGameRecordResult::Failed;
	}

	TArray<uint8> Bytes;
	FMemoryWriter Writer(Bytes, true);
	FSaveGameProxyArchive Ar(Writer);

	UScriptStruct* Struct = const_cast<UScriptStruct*>(Target.GetScriptStruct());
	FSoftObjectPath StructPath(Struct);
	Ar << StructPath;
	if (Ar.IsError())
	{
		TORO_LOG(Error, TEXT("Failed to serialize struct path"));
		return ESaveGameRecordResult::Failed;
	}

	Struct->SerializeItem(Ar, Target.GetMutableMemory(), nullptr);
	if (Ar.IsError())
	{
		TORO_LOG(Error, TEXT("Failed to serialize struct data"));
		return ESaveGameRecordResult::Failed;
	}

	Binary = MoveTemp(Bytes);
	return ESaveGameRecordResult::Success;
}

ESaveGameRecordResult FDataSaveRecord::Pull(FInstancedStruct& Target) const
{
	if (Binary.IsEmpty())
	{
		TORO_LOG(Error, TEXT("Cannot deserialize an invalid struct"));
		return ESaveGameRecordResult::Failed;
	}

	FMemoryReader Reader(Binary, true);
	FSaveGameProxyArchive Ar(Reader);

	FSoftObjectPath StructPath;
	Ar << StructPath;
	if (Ar.IsError())
	{
		TORO_LOG(Error, TEXT("Failed to deserialize struct path"));
		return ESaveGameRecordResult::Failed;
	}

	UScriptStruct* Struct = Cast<UScriptStruct>(StructPath.TryLoad());
	if (!Struct)
	{
		TORO_LOG(Error, TEXT("Cannot determine struct from deserialized struct path"));
		return ESaveGameRecordResult::Failed;
	}

	Target.Reset();
	Target.InitializeAs(Struct);
	Struct->SerializeItem(Ar, Target.GetMutableMemory(), nullptr);
	if (Ar.IsError())
	{
		TORO_LOG(Error, TEXT("Failed to deserialize struct data"));
		return ESaveGameRecordResult::Failed;
	}

	return ESaveGameRecordResult::Success;
}

ESaveGameRecordResult FObjectSaveRecord::Push(UObject& Target)
{
	if (!IsValid(&Target))
	{
		TORO_LOG(Error, TEXT("Cannot serialize an invalid object"));
		return ESaveGameRecordResult::Failed;
	}

	TArray<uint8> Bytes;
	FMemoryWriter Writer(Bytes, true);
	FSaveGameProxyArchive Ar(Writer);
	if (!SerializeObject(Ar, &Target))
	{
		TORO_LOG(Error, TEXT("Failed to serialize object %s"), *GetNameSafe(&Target));
		return ESaveGameRecordResult::Failed;
	}

	Binary = MoveTemp(Bytes);
	return ESaveGameRecordResult::Success;
}

ESaveGameRecordResult FObjectSaveRecord::Pull(UObject& Target) const
{
	if (!IsValid(&Target))
	{
		TORO_LOG(Error, TEXT("Cannot deserialize an invalid object"));
		return ESaveGameRecordResult::Failed;
	}

	FMemoryReader Reader(Binary, true);
	FSaveGameProxyArchive Ar(Reader);
	if (!DeserializeObject(Ar, &Target))
	{
		TORO_LOG(Error, TEXT("Failed to deserialize object %s"), *GetNameSafe(&Target));
		return ESaveGameRecordResult::Failed;
	}

	return ESaveGameRecordResult::Success;
}

ESaveGameRecordResult FActorSaveRecord::Push(AActor& Target)
{
	if (!IsValid(&Target))
	{
		TORO_LOG(Error, TEXT("Cannot serialize an invalid actor"));
		return ESaveGameRecordResult::Failed;
	}

	TArray<uint8> Bytes;
	FMemoryWriter Writer(Bytes, true);
	FSaveGameProxyArchive Ar(Writer);
	if (!SerializeObject(Ar, &Target))
	{
		TORO_LOG(Error, TEXT("Failed to serialize actor %s"), *GetNameSafe(&Target));
		return ESaveGameRecordResult::Failed;
	}

	Binary = MoveTemp(Bytes);
	Behaviors.Reset();

	bool bPartial = false;
	TSet<FGuid> SeenIdentities;
	TArray<UActorBehaviorBase*> Components;
	Target.GetComponents<UActorBehaviorBase>(Components);
	for (UActorBehaviorBase* Behavior : Components)
	{
		if (!IsValid(Behavior) || !Behavior->EligibleForSaving())
		{
			continue;
		}

		const FGuid& Identity = Behavior->GetBehaviorId();
		if (!Identity.IsValid())
		{
			bPartial = true;
			TORO_LOG(Error, TEXT("Skipping behavior %s[%s] due to invalid GUID"),
				*GetNameSafe(&Target), *GetNameSafe(Behavior));
			continue;
		}

		if (SeenIdentities.Contains(Identity))
		{
			bPartial = true;
			TORO_LOG(Error, TEXT("Skipping behavior %s[%s] due to duplicate GUID '%s'"),
				*GetNameSafe(&Target), *GetNameSafe(Behavior), *Identity.ToString());
			continue;
		}

		FObjectSaveRecord Record;
		SeenIdentities.Add(Identity);
		if (Record.Push(*Behavior) == ESaveGameRecordResult::Failed)
		{
			bPartial = true;
			TORO_LOG(Error, TEXT("Skipping behavior %s[%s] with GUID '%s' as it failed to serialize"),
				*GetNameSafe(&Target), *GetNameSafe(Behavior), *Identity.ToString());
			continue;
		}

		Behaviors.Add(Identity, MoveTemp(Record));
	}

	return bPartial ? ESaveGameRecordResult::Partial : ESaveGameRecordResult::Success;
}

ESaveGameRecordResult FActorSaveRecord::Pull(AActor& Target) const
{
	if (!IsValid(&Target))
	{
		TORO_LOG(Error, TEXT("Cannot deserialize an invalid actor"));
		return ESaveGameRecordResult::Failed;
	}

	FMemoryReader Reader(Binary, true);
	FSaveGameProxyArchive Ar(Reader);
	if (!DeserializeObject(Ar, &Target))
	{
		TORO_LOG(Error, TEXT("Failed to deserialize actor %s"), *GetNameSafe(&Target));
		return ESaveGameRecordResult::Failed;
	}

	bool bPartial = false;
	TSet<FGuid> SeenIdentities;
	TArray<UActorBehaviorBase*> Components;
	Target.GetComponents<UActorBehaviorBase>(Components);
	for (UActorBehaviorBase* Behavior : Components)
	{
		if (!IsValid(Behavior) || !Behavior->EligibleForSaving())
		{
			continue;
		}

		const FGuid& Identity = Behavior->GetBehaviorId();
		if (!Identity.IsValid())
		{
			bPartial = true;
			TORO_LOG(Error, TEXT("Skipping behavior %s[%s] due to invalid GUID"),
				*GetNameSafe(&Target), *GetNameSafe(Behavior));
			continue;
		}

		if (SeenIdentities.Contains(Identity))
		{
			bPartial = true;
			TORO_LOG(Error, TEXT("Skipping behavior %s[%s] due to duplicate GUID '%s'"),
				*GetNameSafe(&Target), *GetNameSafe(Behavior), *Identity.ToString());
			continue;
		}

		SeenIdentities.Add(Identity);
		const FObjectSaveRecord* Data = Behaviors.Find(Identity);
		if (Data && Data->Pull(*Behavior) == ESaveGameRecordResult::Failed)
		{
			bPartial = true;
			TORO_LOG(Error, TEXT("Skipping behavior %s[%s] with GUID '%s' as it failed to deserialize"),
				*GetNameSafe(&Target), *GetNameSafe(Behavior), *Identity.ToString());
		}
	}

	return bPartial ? ESaveGameRecordResult::Partial : ESaveGameRecordResult::Success;
}
