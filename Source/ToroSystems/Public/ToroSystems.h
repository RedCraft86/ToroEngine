// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Modules/ModuleManager.h"

/**
 * Runtime systems built on the ToroEngine framework.
 */
class TOROSYSTEMS_API FToroSystemsModule final : public IModuleInterface
{
    virtual void StartupModule() override;
    virtual void ShutdownModule() override;
};
