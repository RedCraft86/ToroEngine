// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "ToroEditor.h"
#include "Interfaces/IPluginManager.h"
#include "Configs/ToroRuntimeSettingsPage.h"

#include "SlateStyles/ToroSlateStyle.h"
#include "SlateStyles/ToroEditorStyle.h"

#include "ToolbarButtons/ToroToolbarButton.h"
#include "ToolbarButtons/Asset/TBRefreshAsset.h"
#include "ToolbarButtons/Asset/TBValidateAsset.h"
#include "ToolbarButtons/Main/TBRestartEditor.h"
#include "ToolbarButtons/Main/TBValidateLevel.h"

#include "DetailsPanels/ToroClassCustomization.h"

#include "DetailsPanels/ToroStructCustomization.h"

#include "Visualizers/ToroComponentVisualizer.h"

void FToroEditorModule::StartupModule()
{
	FToroSlateStyle::Register<FToroEditorStyle>();

	FToroToolbarButton::Register<FTBRefreshAsset>();
	FToroToolbarButton::Register<FTBValidateAsset>();
	FToroToolbarButton::Register<FTBRestartEditor>();
	FToroToolbarButton::Register<FTBValidateLevel>();

	FToroRuntimeSettingsPage::Register();
}

void FToroEditorModule::ShutdownModule()
{
	FToroRuntimeSettingsPage::Unregister();
	FToroClassCustomization::UnregisterAll();
	FToroStructCustomization::UnregisterAll();
	FToroComponentVisualizer::UnregisterAll();
	FToroToolbarButton::UnregisterAll();
	FToroSlateStyle::UnregisterAll();
}

FString FToroEditorModule::GetPluginDir()
{
	static FString PluginDir = IPluginManager::Get().FindPlugin(UE_PLUGIN_NAME)->GetBaseDir();
	return PluginDir;
}

IMPLEMENT_MODULE(FToroEditorModule, ToroEditor)
