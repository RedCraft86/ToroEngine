// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "ToroEditor.h"
#include "Interfaces/IPluginManager.h"
#include "Configs/ToroRuntimeSettingsPage.h"

#include "SlateStyles/ToroSlateStyle.h"
#include "SlateStyles/ToroEditorStyle.h"

#include "ToolbarButtons/ToroToolbarButton.h"
#include "ToolbarButtons/Main/TBRestartEditor.h"
#include "ToolbarButtons/Main/TBValidateLevel.h"

#include "Visualizers/ToroComponentVisualizer.h"

void FToroEditorModule::StartupModule()
{
	FToroSlateStyle::Register<FToroEditorStyle>();

	FToroToolbarButton::Register<FTBRestartEditor>();
	FToroToolbarButton::Register<FTBValidateLevel>();

	FToroRuntimeSettingsPage::Register();
}

void FToroEditorModule::ShutdownModule()
{
	FToroRuntimeSettingsPage::Unregister();

	FToroToolbarButton::UnregisterAll();
	FToroComponentVisualizer::UnregisterAll();
	FToroSlateStyle::UnregisterAll();
}

FString FToroEditorModule::GetPluginDir()
{
	static FString PluginDir = IPluginManager::Get().FindPlugin(UE_PLUGIN_NAME)->GetBaseDir();
	return PluginDir;
}

IMPLEMENT_MODULE(FToroEditorModule, ToroEditor)
