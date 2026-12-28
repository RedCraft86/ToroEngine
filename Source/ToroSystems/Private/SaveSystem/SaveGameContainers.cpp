// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "SaveSystem/SaveGameContainers.h"
#include "SaveSystem/SaveSystemConfig.h"
#include "Compression/OodleDataCompressionUtil.h"
#include "Serialization/NameAsStringProxyArchive.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/MemoryReader.h"
#include "Serialization/MemoryWriter.h"
#include "Utilities/ToroLogging.h"
#include "HAL/FileManager.h"
#include "Dom/JsonObject.h"
#include "Misc/Paths.h"

namespace
{
	class FSaveFileWriter final
	{
		TUniquePtr<FArchive> Writer;
		FString BackupPath;
		FString TempPath;
		FString FilePath;

	public:

		static constexpr const TCHAR* TempSuffix = TEXT(".tmp");
		static constexpr const TCHAR* BackupSuffix = TEXT(".bak");

		FSaveFileWriter() = delete;
		FSaveFileWriter(const FSaveFileWriter&) = delete;
		FSaveFileWriter& operator=(const FSaveFileWriter&) = delete;

		explicit FSaveFileWriter(const FString& Path)
			: BackupPath(Path + BackupSuffix)
			, TempPath(Path + TempSuffix)
			, FilePath(Path)
		{
			IFileManager& Files = IFileManager::Get();
			if (Files.MakeDirectory(*FPaths::GetPath(FilePath), true))
			{
				Writer.Reset(Files.CreateFileWriter(*TempPath));
				if (Writer.IsValid() && Writer->IsError())
				{
					Writer.Reset();
				}
			}
		}

		~FSaveFileWriter()
		{
			Discard();
		}

		[[nodiscard]] FORCEINLINE const FArchive* operator->() const
		{
			return Writer.Get();
		}

		[[nodiscard]] FORCEINLINE FArchive& operator*() const
		{
			return *Writer;
		}

		[[nodiscard]] FORCEINLINE explicit operator bool() const
		{
			return Writer.IsValid();
		}

		template<typename T>
		FORCEINLINE FSaveFileWriter& operator<<(const T& Value)
		{
			if (Writer.IsValid())
			{
				*Writer << const_cast<T&>(Value);
			}
			return *this;
		}

		void Discard()
		{
			if (Writer.IsValid())
			{
				Writer->Close();
				Writer.Reset();
				IFileManager::Get().Delete(*TempPath);
			}
		}

		[[nodiscard]] bool Commit()
		{
			if (!Writer.IsValid())
			{
				return false;
			}

			const bool bClosed = !Writer->IsError() && Writer->Close();
			Writer.Reset();

			IFileManager& Files = IFileManager::Get();
			if (!bClosed)
			{
				TORO_LOG(Error, TEXT("Failed to write save '%s'"), *TempPath);
				Files.Delete(*TempPath);
				return false;
			}

			if (!Files.FileExists(*TempPath))
			{
				TORO_LOG(Error, TEXT("Save temp file was not written to '%s'"), *TempPath);
				return false;
			}

			const bool bHadFile = Files.FileExists(*FilePath);
			if (bHadFile && !Files.Move(*BackupPath, *FilePath, true, true))
			{
				TORO_LOG(Error,
					TEXT("Failed to back up existing save '%s'. New save kept at '%s'"),
					*FilePath, *TempPath
				);
				return false;
			}

			if (!Files.Move(*FilePath, *TempPath, true, true))
			{
				if (bHadFile && !Files.Move(*FilePath, *BackupPath, true, true))
				{
					TORO_LOG(Error, TEXT("Failed to restore save backup '%s'"), *BackupPath);
				}

				TORO_LOG(Error,
					TEXT("Failed to replace save '%s'. New save kept at '%s'"),
					*FilePath, *TempPath
				);
				return false;
			}

			Files.Delete(*BackupPath);
			return true;
		}
	};

	class FSaveFileReader final
	{
		TUniquePtr<FArchive> Reader;
		bool bFileMissing;

	public:

		FSaveFileReader() = delete;
		FSaveFileReader(const FSaveFileReader&) = delete;
		FSaveFileReader& operator=(const FSaveFileReader&) = delete;

		explicit FSaveFileReader(const FString& Path)
		{
			IFileManager& Files = IFileManager::Get();
			bFileMissing = !Files.FileExists(*Path);
			if (!bFileMissing)
			{
				Reader.Reset(Files.CreateFileReader(*Path));
				if (Reader.IsValid() && Reader->IsError())
				{
					Reader.Reset();
				}
			}
		}

		~FSaveFileReader()
		{
			if (Reader.IsValid())
			{
				Reader->Close();
				Reader.Reset();
			}
		}

		[[nodiscard]] FORCEINLINE const FArchive* operator->() const
		{
			return Reader.Get();
		}

		[[nodiscard]] FORCEINLINE FArchive& operator*() const
		{
			return *Reader;
		}

		[[nodiscard]] FORCEINLINE explicit operator bool() const
		{
			return Reader.IsValid();
		}

		template<typename T>
		FORCEINLINE FSaveFileReader& operator<<(const T& Value)
		{
			if (Reader.IsValid())
			{
				*Reader << const_cast<T&>(Value);
			}
			return *this;
		}

		[[nodiscard]] FORCEINLINE bool IsMissing() const
		{
			return bFileMissing;
		}
	};

	bool ValidateSaveSlot(uint8 Slot, bool bLogOutOfBounds)
	{
		if (Slot != 0)
		{
			return true;
		}

		if (bLogOutOfBounds)
		{
			TORO_LOG(Error, TEXT("Slotted save's slot number must be between 1 and 255 (both inclusive)"));
		}

		return false;
	}

	FString SaveGameDirectory()
	{
		static FString Path = FPaths::ProjectSavedDir() / TEXT("SaveGames")
#if WITH_EDITOR
			/ TEXT("Editor");
#else
			/ USaveSystemConfig::Get().GetSavePathAppendage();
#endif

		return Path;
	}

	ESaveGameIOResult WriteSaveFile(const FString& Path, int32 CurrentSchema,
		TFunctionRef<bool(FArchive&)> WriteHeader, TFunctionRef<void(FArchive&)> WritePayload)
	{
		FSaveFileWriter FileWriter(Path);
		if (!FileWriter)
		{
			return ESaveGameIOResult::WriteFailed;
		}

		FileWriter << CurrentSchema;
		if (FileWriter->IsError())
		{
			return ESaveGameIOResult::SerializeFailed;
		}

		if (!WriteHeader(*FileWriter))
		{
			return ESaveGameIOResult::InvalidHeader;
		}
		if (FileWriter->IsError())
		{
			return ESaveGameIOResult::SerializeFailed;
		}

		TArray<uint8> RawPayload;
		FMemoryWriter PayloadWriter(RawPayload, true);
		FNameAsStringProxyArchive PayloadAr(PayloadWriter);
		WritePayload(PayloadAr);
		if (PayloadAr.IsError())
		{
			return ESaveGameIOResult::SerializeFailed;
		}

		TArray<uint8> CompressedPayload;
		if (!FOodleCompressedArray::CompressTArray(CompressedPayload, RawPayload,
			FOodleDataCompression::ECompressor::Kraken, FOodleDataCompression::ECompressionLevel::SuperFast))
		{
			return ESaveGameIOResult::CompressionFailed;
		}

		FileWriter << CompressedPayload;
		if (FileWriter->IsError())
		{
			return ESaveGameIOResult::SerializeFailed;
		}

		return FileWriter.Commit() ? ESaveGameIOResult::Success : ESaveGameIOResult::WriteFailed;
	}

	ESaveGameIOResult ReadSaveFile(const FString& Path, bool bHeaderOnly, int32 CurrentSchema,
		TFunctionRef<bool(FArchive&)> ReadHeader, TFunctionRef<void(FArchive&)> ReadPayload)
	{
		FSaveFileReader FileReader(Path);
		if (!FileReader)
		{
			return FileReader.IsMissing()
				? ESaveGameIOResult::MissingFile
				: ESaveGameIOResult::ReadFailed;
		}

		int32 SavedSchema;
		FileReader << SavedSchema;
		if (FileReader->IsError())
		{
			return ESaveGameIOResult::SerializeFailed;
		}
		if (SavedSchema != CurrentSchema)
		{
			return ESaveGameIOResult::SchemaMismatch;
		}

		if (!ReadHeader(*FileReader))
		{
			return ESaveGameIOResult::InvalidHeader;
		}
		if (FileReader->IsError())
		{
			return ESaveGameIOResult::SerializeFailed;
		}

		if (bHeaderOnly)
		{
			return ESaveGameIOResult::Success;
		}

		TArray<uint8> CompressedPayload;
		FileReader << CompressedPayload;
		if (FileReader->IsError())
		{
			return ESaveGameIOResult::SerializeFailed;
		}

		TArray<uint8> RawPayload;
		if (!FOodleCompressedArray::DecompressToTArray(RawPayload, CompressedPayload))
		{
			return ESaveGameIOResult::CompressionFailed;
		}

		FMemoryReader PayloadReader(RawPayload, true);
		FNameAsStringProxyArchive PayloadAr(PayloadReader);
		ReadPayload(PayloadAr);

		if (PayloadAr.IsError() || PayloadAr.Tell() != PayloadAr.TotalSize())
		{
			return ESaveGameIOResult::SerializeFailed;
		}

		return ESaveGameIOResult::Success;
	}
}

FGlobalSaveContainer::FGlobalSaveContainer()
	: HeaderData(MakeShared<FJsonObject>())
{
}

bool FGlobalSaveContainer::SetActiveSlot(uint8 Slot)
{
	if (ValidateSaveSlot(Slot, true))
	{
		LastSlot = Slot;
		return true;
	}

	return false;
}

TOptional<uint8> FGlobalSaveContainer::GetActiveSlot() const
{
	return ValidateSaveSlot(LastSlot, false) ? LastSlot : TOptional<uint8>();
}

bool FGlobalSaveContainer::AddFlag(const FGameplayTag& Flag)
{
	if (Flag.IsValid() && !Flags.Contains(Flag))
	{
		Flags.Add(Flag);
		return true;
	}

	return false;
}

bool FGlobalSaveContainer::RemoveFlag(const FGameplayTag& Flag)
{
	if (Flag.IsValid() && Flags.Contains(Flag))
	{
		Flags.Remove(Flag);
		return true;
	}

	return false;
}

bool FGlobalSaveContainer::HasFlag(const FGameplayTag& Flag) const
{
	return Flag.IsValid() && Flags.Contains(Flag);
}

const FJsonObject* FGlobalSaveContainer::GetHeader() const
{
	return HeaderData.Get();
}

FString FGlobalSaveContainer::GetFilePath()
{
	return SaveGameDirectory() / TEXT("Global.tsav");
}

ESaveGameIOResult FGlobalSaveContainer::Save(const TFunction<void(FJsonObject&)>& WriteHeader)
{
	return WriteSaveFile(GetFilePath(), Schema,
		[this, &WriteHeader](FArchive& Ar) -> bool
		{
			FString HeaderStr;
			if (!HeaderData.IsValid())
			{
				HeaderData = MakeShared<FJsonObject>();
			}

			if (WriteHeader)
			{
				WriteHeader(*HeaderData.Get());
			}

			const TSharedRef<TJsonWriter<TCHAR, TCondensedJsonPrintPolicy<TCHAR>>> JsonWriter
				= TJsonWriterFactory<TCHAR, TCondensedJsonPrintPolicy<TCHAR>>::Create(&HeaderStr, 0);
			if (!FJsonSerializer::Serialize(HeaderData.ToSharedRef(), JsonWriter, true))
			{
				Ar.SetError();
				return false;
			}

			Ar << HeaderStr;
			return true;
		},
		[this](FArchive& Ar)
		{
			Ar << LastSlot << Flags;
		}
	);
}

ESaveGameIOResult FGlobalSaveContainer::Load(const TFunction<void(const FJsonObject&)>& ReadHeader)
{
	uint8 TempLastSlot = 0;
	TSet<FGameplayTag> TempFlags;
	TSharedPtr<FJsonObject> ParsedHeader;
	const ESaveGameIOResult Result = ReadSaveFile(GetFilePath(), false, Schema,
		[&ParsedHeader](FArchive& Ar) -> bool
		{
			FString HeaderStr;
			Ar << HeaderStr;

			const TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(HeaderStr);
			if (!FJsonSerializer::Deserialize(JsonReader, ParsedHeader))
			{
				Ar.SetError();
				return false;
			}

			return true;
		},
		[&TempLastSlot, &TempFlags](FArchive& Ar)
		{
			Ar << TempLastSlot << TempFlags;
		}
	);

	if (Result == ESaveGameIOResult::Success
		|| Result == ESaveGameIOResult::MissingFile)
	{
		LastSlot = TempLastSlot;
		Flags = MoveTemp(TempFlags);
		HeaderData = ParsedHeader.IsValid() ? ParsedHeader : MakeShared<FJsonObject>();
		if (ParsedHeader.IsValid() && ReadHeader)
		{
			ReadHeader(*ParsedHeader);
		}
	}

	return Result;
}

bool FSlottedSaveContainer::AddFlag(const FGameplayTag& Flag)
{
	if (Flag.IsValid() && !Flags.Contains(Flag))
	{
		Flags.Add(Flag);
		return true;
	}

	return false;
}

bool FSlottedSaveContainer::RemoveFlag(const FGameplayTag& Flag)
{
	if (Flag.IsValid() && Flags.Contains(Flag))
	{
		Flags.Remove(Flag);
		return true;
	}

	return false;
}

bool FSlottedSaveContainer::HasFlag(const FGameplayTag& Flag) const
{
	return Flag.IsValid() && Flags.Contains(Flag);
}

FDataSaveRecord* FSlottedSaveContainer::GetDataRecord(const FToroIdentity& Identity, bool bFindOnly)
{
	if (!Identity.IsValid())
	{
		return nullptr;
	}

	return bFindOnly ? DataRecords.Find(Identity) : &DataRecords.FindOrAdd(Identity);
}

FObjectSaveRecord* FSlottedSaveContainer::GetObjectRecord(const FToroIdentity& Identity, bool bFindOnly)
{
	if (!Identity.IsValid())
	{
		return nullptr;
	}

	return bFindOnly ? ObjectRecords.Find(Identity) : &ObjectRecords.FindOrAdd(Identity);
}

FActorSaveRecord* FSlottedSaveContainer::GetActorRecord(const FToroIdentity& Identity, bool bFindOnly)
{
	if (!Identity.IsValid())
	{
		return nullptr;
	}

	return bFindOnly ? ActorRecords.Find(Identity) : &ActorRecords.FindOrAdd(Identity);
}

FString FSlottedSaveContainer::GetFilePath(uint8 Slot)
{
	return SaveGameDirectory() / FString::Printf(TEXT("Slot_%02d.tsav"), Slot);
}

bool FSlottedSaveContainer::DoesSlotExist(uint8 Slot)
{
	return ValidateSaveSlot(Slot, false)
		&& IFileManager::Get().FileExists(*GetFilePath(Slot));
}

ESaveGameIOResult FSlottedSaveContainer::DeleteSlot(uint8 Slot)
{
	if (!ValidateSaveSlot(Slot, true))
	{
		return ESaveGameIOResult::InvalidSlot;
	}

	IFileManager& Files = IFileManager::Get();
	const FString SavePath = GetFilePath(Slot);
	if (!Files.FileExists(*SavePath))
	{
		return ESaveGameIOResult::MissingFile;
	}

	if (!Files.Delete(*SavePath))
	{
		return ESaveGameIOResult::DeleteFailed;
	}

	return ESaveGameIOResult::Success;
}

ESaveGameIOResult FSlottedSaveContainer::SaveSlot(uint8 Slot,
	const TFunction<void(FJsonObject&)>& WriteHeader)
{
	if (!ValidateSaveSlot(Slot, true))
	{
		return ESaveGameIOResult::InvalidSlot;
	}

	const FDateTime TimeNow = FDateTime::UtcNow();
	double PlayTime = TotalPlayTime;
	if (LastAccessTime.IsSet())
	{
		PlayTime += FMath::Max(0.0, (TimeNow - LastAccessTime.GetValue()).GetTotalSeconds());
	}

	const ESaveGameIOResult Result = WriteSaveFile(GetFilePath(Slot), Schema,
		[&WriteHeader, TimeNow, PlayTime](FArchive& Ar) -> bool
		{
			FString HeaderStr;
			const TSharedPtr<FJsonObject> HeaderData = MakeShared<FJsonObject>();

			HeaderData->SetNumberField(FIELD_SaveTime, TimeNow.GetTicks());
			HeaderData->SetNumberField(FIELD_PlayTime, PlayTime);

			if (WriteHeader)
			{
				WriteHeader(*HeaderData.Get());
			}

			const TSharedRef<TJsonWriter<TCHAR, TCondensedJsonPrintPolicy<TCHAR>>> JsonWriter
				= TJsonWriterFactory<TCHAR, TCondensedJsonPrintPolicy<TCHAR>>::Create(&HeaderStr, 0);
			if (!FJsonSerializer::Serialize(HeaderData.ToSharedRef(), JsonWriter, true))
			{
				Ar.SetError();
				return false;
			}

			Ar << HeaderStr;
			return true;
		},
		[this](FArchive& Ar)
		{
			Ar << Flags << DataRecords << ObjectRecords << ActorRecords;
		}
	);

	if (Result == ESaveGameIOResult::Success)
	{
		TotalPlayTime = PlayTime;
		LastAccessTime = TimeNow;
	}

	return Result;
}

ESaveGameIOResult FSlottedSaveContainer::LoadSlot(uint8 Slot,
	bool bOnlyHeader, const TFunction<void(const FJsonObject&)>& ReadHeader)
{
	if (!ValidateSaveSlot(Slot, true))
	{
		return ESaveGameIOResult::InvalidSlot;
	}

	TSet<FGameplayTag> TempFlags;
	TMap<FToroIdentity, FDataSaveRecord> TempDataRecords;
	TMap<FToroIdentity, FObjectSaveRecord> TempObjectRecords;
	TMap<FToroIdentity, FActorSaveRecord> TempActorRecords;
	TSharedPtr<FJsonObject> ParsedHeader;

	const ESaveGameIOResult Result = ReadSaveFile(GetFilePath(Slot), bOnlyHeader, Schema,
		[&ParsedHeader](FArchive& Ar) -> bool
		{
			FString HeaderStr;
			Ar << HeaderStr;
			const TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(HeaderStr);
			if (!FJsonSerializer::Deserialize(JsonReader, ParsedHeader))
			{
				Ar.SetError();
				return false;
			}

			return true;
		},
		[&TempFlags, &TempDataRecords, &TempObjectRecords, &TempActorRecords](FArchive& Ar)
		{
			Ar << TempFlags << TempDataRecords << TempObjectRecords << TempActorRecords;
		}
	);

	if (!bOnlyHeader && (Result == ESaveGameIOResult::Success
		|| Result == ESaveGameIOResult::MissingFile))
	{
		TotalPlayTime = 0.0;
		if (ParsedHeader.IsValid())
		{
			ParsedHeader->TryGetNumberField(FIELD_PlayTime, TotalPlayTime);
		}
		LastAccessTime = FDateTime::UtcNow();

		Flags = MoveTemp(TempFlags);
		DataRecords = MoveTemp(TempDataRecords);
		ObjectRecords = MoveTemp(TempObjectRecords);
		ActorRecords = MoveTemp(TempActorRecords);
	}

	if (Result == ESaveGameIOResult::Success && ReadHeader)
	{
		ReadHeader(*ParsedHeader);
	}

	return Result;
}
