// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "ToroEditor.h"
#include "Interfaces/IPluginManager.h"
#include "Configs/ToroRuntimeSettingsPage.h"
#include "Visualizers/ToroEditorVisualizer.h"

#include "SlateStyles/ToroSlateStyle.h"
#include "SlateStyles/ToroEditorStyle.h"

#include "ToolbarButtons/ToroToolbarButton.h"
#include "ToolbarButtons/Asset/TBRefreshAsset.h"
#include "ToolbarButtons/Asset/TBValidateAsset.h"
#include "ToolbarButtons/Main/TBRestartEditor.h"
#include "ToolbarButtons/Main/TBValidateLevel.h"

#include "MovieTrack/ToroMovieTrackEditor.h"
#include "MovieTrack/SubtitleMovieTrackEditor.h"

#include "Visualizers/ToroComponentVisualizer.h"

#include "DetailsPanels/ToroStructCustomization.h"
#include "DetailsPanels/Struct/ToroInlineStructCustomization.h"
#include "DetailsPanels/Struct/ToroButtonStructCustomization.h"
#include "DetailsPanels/Struct/ToroWidgetOverridesCustomization.h"
#include "DetailsPanels/Struct/ToroTextCustomization.h"
#include "DetailsPanels/Struct/GameActionListCustomization.h"
#include "DetailsPanels/Struct/GameConditionListCustomization.h"

#include "DetailsPanels/ToroClassCustomization.h"
#include "DetailsPanels/Class/ToroActorCustomization.h"
#include "DetailsPanels/Class/ToroCharacterCustomization.h"
#include "DetailsPanels/Class/ToroDatabaseCustomization.h"
#include "DetailsPanels/Class/ActorBehaviorCustomization.h"
#include "DetailsPanels/Class/ToroWorldSettingsCustomization.h"
#include "DetailsPanels/Class/ItemDefinitionCustomization.h"

#include "Actors/ToroActor.h"
#include "Actors/ToroVolume.h"
#include "Actors/ToroCharacter.h"
#include "DataTypes/InlineCurves.h"
#include "DataTypes/ToroIdentity.h"
#include "AsyncMessageId.h"

void FToroEditorModule::StartupModule()
{
	FToroSlateStyle::Register<FToroEditorStyle>();

	FToroToolbarButton::Register<FTBRefreshAsset>();
	FToroToolbarButton::Register<FTBValidateAsset>();
	FToroToolbarButton::Register<FTBRestartEditor>();
	FToroToolbarButton::Register<FTBValidateLevel>();

	FToroMovieTrackEditor::Register<FSubtitleMovieTrackEditor>();

	FToroStructCustomization::Register<FToroInlineStructCustomization, FInlineFloatCurve>();
	FToroStructCustomization::Register<FToroInlineStructCustomization, FInlineVectorCurve>();
	FToroStructCustomization::Register<FToroInlineStructCustomization, FInlineColorCurve>();
	FToroStructCustomization::Register<FToroInlineStructCustomization, FToroIdentity>();
	FToroStructCustomization::Register<FToroInlineStructCustomization, FAsyncMessageId>();
	FToroStructCustomization::Register<FToroButtonStructCustomization, FToroButtonStruct>();
	FToroStructCustomization::Register<FToroWidgetOverridesCustomization, FToroWidgetOverrides>();
	FToroStructCustomization::Register<FToroTextCustomization, FToroText>();
	FToroStructCustomization::Register<FGameActionListCustomization, FGameActionList>();
	FToroStructCustomization::Register<FGameConditionListCustomization, FGameConditionList>();

	FToroClassCustomization::Register<FToroActorCustomization, AToroActor>();
	FToroClassCustomization::Register<FToroActorCustomization, AToroVolume>();
	FToroClassCustomization::Register<FToroCharacterCustomization, AToroCharacter>();
	FToroClassCustomization::Register<FToroDatabaseCustomization, UToroDatabase>();
	FToroClassCustomization::Register<FActorBehaviorCustomization, UActorBehaviorBase>();
	FToroClassCustomization::Register<FToroWorldSettingsCustomization, AToroWorldSettings>();
	FToroClassCustomization::Register<FItemDefinitionCustomization, UItemDefinition>();

	FToroRuntimeSettingsPage::Register();
	FToroEditorVisualizer::Register();
}

void FToroEditorModule::ShutdownModule()
{
	FToroEditorVisualizer::Unregister();
	FToroRuntimeSettingsPage::Unregister();
	FToroClassCustomization::UnregisterAll();
	FToroStructCustomization::UnregisterAll();
	FToroComponentVisualizer::UnregisterAll();
	FToroMovieTrackEditor::UnregisterAll();
	FToroToolbarButton::UnregisterAll();
	FToroSlateStyle::UnregisterAll();
}

FString FToroEditorModule::GetPluginDir()
{
	static FString PluginDir = IPluginManager::Get().FindPlugin(UE_PLUGIN_NAME)->GetBaseDir();
	return PluginDir;
}

IMPLEMENT_MODULE(FToroEditorModule, ToroEditor)
