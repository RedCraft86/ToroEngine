// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "HAL/FileManager.h"
#include "Utilities/ToroLogging.h"
#include "Widgets/Notifications/SNotificationList.h"
#include "Framework/Notifications/NotificationManager.h"
#include "Misc/ConfigCacheIni.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "ToroEditor.h"
#include "Editor.h"

#define LOCTEXT_NAMESPACE "ToroEditor"

/**
 * Applies bundled ToroEngine presets to the project's default config files.
 * Restart the editor after applying presets to load the updated defaults.
 */
class FToroConfigSettingsMerge final
{
public:

	/**
	 * Applies each bundled INI preset to its corresponding project default config file.
	 * Optionally, can cause the unreal editor to restart.
	 */
	static void MergeAllConfigs(bool bRestartEditor = true)
	{
		static FString PluginDir = FToroEditorModule::GetPluginDir() / TEXT("Config/Presets");
		static FString ProjectDir = FPaths::ProjectDir() / TEXT("Config");

		TArray<FString> PresetFiles;
		IFileManager::Get().FindFiles(PresetFiles, *PluginDir, TEXT(".ini"));
		for (const FString& PresetFile : PresetFiles)
		{
			Merge(PluginDir / PresetFile, ProjectDir / (TEXT("Default") + PresetFile));
		}

		if (bRestartEditor)
		{
			FUnrealEdMisc::Get().RestartEditor(false);
		}
	}

	/**
	 * Applies a preset to a project default config.
	 * Creates the destination if missing; replaces matching keys otherwise.
	 * Returns false if play or simulation is active or the file operation fails.
	 */
	static bool Merge(const FString& Src, const FString& Dest)
	{
		const auto ReportResult = [](bool bSuccess, const FText& Message) -> bool
		{
			if (bSuccess)
			{
				TORO_LOG(Info, TEXT("%s"), *Message.ToString());
			}
			else
			{
				TORO_LOG(Warning, TEXT("%s"), *Message.ToString());
			}

			FNotificationInfo Info(Message);
			Info.ExpireDuration = 10.0f;
			if (const TSharedPtr<SNotificationItem> Item = FSlateNotificationManager::Get().AddNotification(Info))
			{
				Item->SetCompletionState(bSuccess ? SNotificationItem::CS_Success : SNotificationItem::CS_Fail);
			}

			return bSuccess;
		};

		if (GEditor && GEditor->PlayWorld)
		{
			return ReportResult(false, LOCTEXT("CfgMergePIEActive",
				"End Play or Simulate before applying default configs."));
		}

		IFileManager& Files = IFileManager::Get();
		const FString SrcPath = Src.TrimStartAndEnd();
		const FString DestPath = Dest.TrimStartAndEnd();
		if (SrcPath.IsEmpty() || DestPath.IsEmpty() || !Files.FileExists(*SrcPath))
		{
			return false;
		}

		if (!Files.FileExists(*DestPath))
		{
			if (Files.Copy(*DestPath, *SrcPath, false, true) != COPY_OK)
			{
				return ReportResult(false, LOCTEXT("CfgMergeFileCopyFailed",
					"Could not copy preset config to project default configs.")
				);
			}

			return ReportResult(true, FText::Format(LOCTEXT("CfgMergePresetCopied",
				"Created {0} with ToroEngine defaults. Restart Unreal Editor to load the new settings."),
				FText::FromString(FPaths::GetCleanFilename(DestPath))
			));
		}

		// Src loading
		FConfigFile Source;
		int32 EntryCount = 0;
		{
			FString SourceData;
			if (!FFileHelper::LoadFileToString(SourceData, *SrcPath))
			{
				return ReportResult(false, FText::Format(LOCTEXT("CfgMergeSourceReadFailed",
					"Cannot read the preset source: {0}"),
					FText::FromString(SrcPath)
				));
			}

			Source.ProcessInputFileContents(SourceData, SrcPath);

			for (const TPair<FString, FConfigSection>& Section : Source)
			{
				EntryCount += Section.Value.Num();
			}

			if (EntryCount == 0)
			{
				return true;
			}
		}

		// Dest loading
		FConfigFile Destination;
		{
			FString DestinationData;
			if (!FFileHelper::LoadFileToString(DestinationData, *DestPath))
			{
				return ReportResult(false, FText::Format(LOCTEXT("CfgMergeDestReadFailed",
					"Cannot read the preset destination: {0}"),
					FText::FromString(DestPath)
				));
			}

			Destination.ProcessInputFileContents(DestinationData, DestPath);
		}

		for (const TPair<FString, FConfigSection>& Section : Source)
		{
			for (const TPair<FName, FConfigValue>& Entry : Section.Value)
			{
				Destination.SetString(*Section.Key, *Entry.Key.ToString(), *Entry.Value.GetValue());
			}
		}

		FString MergedText;
		Destination.WriteToString(MergedText, DestPath);
		if (!FFileHelper::SaveStringToFile(MergedText, *DestPath))
		{
			return ReportResult(false, FText::Format(LOCTEXT("CfgMergeDestWriteFailed",
				"Cannot save {0}. Check file permissions or source-control checkout."),
				FText::FromString(DestPath)
			));
		}

		return ReportResult(true, FText::Format(LOCTEXT("CfgMergeAppliedPreset",
			"Saved {0} ToroEngine defaults to {1}. Restart Unreal Editor to load the new settings."),
			FText::AsNumber(EntryCount), FText::FromString(FPaths::GetCleanFilename(*DestPath))
		));
	}
};
#undef LOCTEXT_NAMESPACE
