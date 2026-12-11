// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "DataAssets/ToroDatabaseSubsystem.h"
#include "DataAssets/ToroDatabaseConfig.h"
#include "Utilities/ToroUtilities.h"
#include "Engine/World.h"

UToroDatabaseSubsystem* UToroDatabaseSubsystem::Get(const UObject* Context)
{
	const UWorld* World = ToroEngine::GetWorld(Context);
	return IsValid(World) ? World->GetSubsystem<UToroDatabaseSubsystem>() : nullptr;
}

const FInstancedStruct& UToroDatabaseSubsystem::GetInternal(const FGameplayTag& Key)
{
	if (!Key.IsValid())
	{
		return UToroDatabase::EmptyValue;
	}

	const UToroDatabase* Database = nullptr;
	for (TPair<TObjectPtr<const UToroDatabase>, float>& CacheEntry : DatabaseCache)
	{
		if (IsValid(CacheEntry.Key) && CacheEntry.Key->DoesKeyExist(Key))
		{
			Database = CacheEntry.Key;
			CacheEntry.Value = UToroDatabaseConfig::Get().CacheTime;
		}
	}

	if (!IsValid(Database))
	{
		for (const TSoftObjectPtr<UToroDatabase>& SoftDatabase : UToroDatabaseConfig::Get().Databases)
		{
			const UToroDatabase* LoadedDatabase = SoftDatabase.LoadSynchronous();
			if (IsValid(LoadedDatabase) && !DatabaseCache.Contains(LoadedDatabase))
			{
				if (LoadedDatabase->DoesKeyExist(Key))
				{
					Database = LoadedDatabase;
					DatabaseCache.Add(LoadedDatabase, UToroDatabaseConfig::Get().CacheTime);
				}
			}
		}
	}

	return IsValid(Database) ? Database->GetValue(Key) : UToroDatabase::EmptyValue;
}

void UToroDatabaseSubsystem::Tick(float DeltaTime)
{
	for (auto It = DatabaseCache.CreateIterator(); It; ++It)
	{
		if ((It.Value() -= DeltaTime) <= 0.0f || !IsValid(It.Key()))
		{
			It.RemoveCurrent();
		}
	}
}

bool UToroDatabaseSubsystem::IsTickable() const
{
	return !DatabaseCache.IsEmpty();
}

bool UToroDatabaseSubsystem::IsTickableWhenPaused() const
{
	return true;
}

void UToroDatabaseSubsystem::Deinitialize()
{
	DatabaseCache.Empty();
	Super::Deinitialize();
}

bool UToroDatabaseSubsystem::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	return WorldType == EWorldType::Game
		|| WorldType == EWorldType::Editor
		|| WorldType == EWorldType::PIE;
}
