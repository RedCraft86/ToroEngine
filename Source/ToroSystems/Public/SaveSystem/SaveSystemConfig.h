// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Utilities/ToroRuntimeSettings.h"
#include "SaveSystemConfig.generated.h"

UCLASS(Config = Game, DefaultConfig, NotBlueprintable, BlueprintType)
class TOROSYSTEMS_API USaveSystemConfig : public UToroRuntimeSettings
{
	GENERATED_BODY()

public:

	USaveSystemConfig()
		: DemoName(NAME_None)
	{}

	TORO_RUNTIME_SETTINGS_GETTER(USaveSystemConfig);

	UPROPERTY(Config, EditAnywhere, Category = SaveSystem)
	FName DemoName;

	[[nodiscard]] FString GetSavePathAppendage() const
	{
		return DemoName.IsNone() ? TEXT("Prod") : DemoName.ToString();
	}
};
