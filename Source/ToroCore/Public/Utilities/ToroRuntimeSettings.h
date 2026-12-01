// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Templates/SubclassOf.h"
#include "Engine/DeveloperSettings.h"
#include "ToroRuntimeSettings.generated.h"

/**
 * Base for config-backed runtime settings shown together on the ToroEngine Project Settings page.
 * Define editable settings as Config properties on a concrete native subclass.
 * Subclasses in other modules need direct dependencies on ToroCore and DeveloperSettings.
 */
UCLASS(Abstract, MinimalAPI, Config = Game, DefaultConfig, NotBlueprintable, BlueprintType)
class UToroRuntimeSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:

	TOROCORE_API UToroRuntimeSettings();

	/** Returns the read-only defaults for a concrete settings class, or nullptr if class is invalid or abstract. */
	UFUNCTION(BlueprintPure, Category = ToroEngine,
		meta = (DeterminesOutputType = Class, CompactNodeTitle = "ToroEngine Settings"))
	static TOROCORE_API const UToroRuntimeSettings* GetToroEngineSettings(
		UPARAM(meta = (AllowAbstract = false)) TSubclassOf<UToroRuntimeSettings> Class);

	/** Returns the read-only class defaults for a ToroRuntimeSettings. */
	template<typename T>
	static const T* Get()
	{
		static_assert(TIsDerivedFrom<T, UToroRuntimeSettings>::Value, "T must derive from UToroRuntimeSettings.");
		return GetDefault<T>();
	}

#if WITH_EDITOR
private:
	virtual bool SupportsAutoRegistration() const override
	{
		return false;
	}
#endif
};
