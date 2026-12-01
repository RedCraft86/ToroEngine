// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Modules/ModuleManager.h"

/**
 * Editor extensions for the ToroEngine runtime framework.
 */
class TOROEDITOR_API FToroEditorModule final : public IModuleInterface
{
    virtual void StartupModule() override;
    virtual void ShutdownModule() override;
};
