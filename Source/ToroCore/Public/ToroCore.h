// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Modules/ModuleManager.h"

/**
 * Base runtime module for the ToroEngine framework.
 */
class TOROCORE_API FToroCoreModule final: public IModuleInterface
{
    virtual void StartupModule() override;
    virtual void ShutdownModule() override;
};
