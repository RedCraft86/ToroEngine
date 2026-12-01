// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "ToroEditor.h"
#include "Misc/ToroRuntimeSettingsPage.h"

void FToroEditorModule::StartupModule()
{
	FToroRuntimeSettingsPage::Register();
}

void FToroEditorModule::ShutdownModule()
{
	FToroRuntimeSettingsPage::Unregister();
}

IMPLEMENT_MODULE(FToroEditorModule, ToroEditor)
