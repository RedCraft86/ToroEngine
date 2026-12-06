// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UserInterfaceTypes.h"
#include "Templates/SubclassOf.h"
#include "UObject/SoftObjectPtr.h"
#include "Utilities/ToroRuntimeSettings.h"
#include "UserInterfaceConfig.generated.h"

class UToroMenuWidget;
class UToroUserWidget;

/**
 * Project-wide UI settings for reading-time estimates, menu classes,
 * and widgets added automatically to the player HUD.
 */
UCLASS(Config = Game, DefaultConfig, NotBlueprintable, BlueprintType)
class TOROSYSTEMS_API UUserInterfaceConfig final : public UToroRuntimeSettings
{
	GENERATED_BODY()

public:

	UUserInterfaceConfig();

	/** Returns the active project UI settings. */
	TORO_RUNTIME_SETTINGS_GETTER(UUserInterfaceConfig);

	/** Minimum reading time in seconds for text that contains more than whitespace. */
	UPROPERTY(Config, EditAnywhere, Category = Reading,DisplayName = "Min Duration",
		meta = (ClampMin = 1.0f, UIMin = 1.0f, Units = "s"))
	float MinReadDuration;

	/** Reading speed in characters per second. Punctuation can add extra reading time. */
	UPROPERTY(Config, EditAnywhere, Category = Reading, DisplayName = "Characters per Second",
		meta = (ClampMin = 1.0f, UIMin = 1.0f))
	float CharsReadPerSecond;

	/** Widgets the HUD loads into their assigned Gameplay or Overlay layers when it starts. */
	UPROPERTY(Config, EditAnywhere, Category = Widgets, NoClear,
		meta = (AllowAbstract = false, ValidEnumValues = "Gameplay,Overlay"))
	TMap<TSoftClassPtr<UToroUserWidget>, EToroWidgetLayer> AutoWidgets;

	/** Maps each native menu class to a concrete Widget Blueprint derived from it. */
	UPROPERTY(Config, EditAnywhere, Category = Widgets)
	TMap<TSoftClassPtr<UToroMenuWidget>, TSoftClassPtr<UToroMenuWidget>> MenuWidgets;

	/**
	 * Estimates reading time in seconds. Empty or whitespace-only text returns zero.
	 * @param ExtraTime Nonnegative seconds added after applying the minimum duration.
	 */
	float CalcReadingTime(const FText& Text, float ExtraTime = 0.0f) const;

	/**
	 * Synchronously loads the Widget Blueprint assigned to the exact native BaseClass.
	 * If no Blueprint is assigned, returns BaseClass when it is concrete.
	 * Returns nullptr for an invalid or non-native base, an unassigned abstract base,
	 * or an assignment that fails to load or is not a valid concrete Blueprint subclass.
	 */
	TSubclassOf<UToroMenuWidget> GetMenuClass(const TSubclassOf<UToroMenuWidget>& BaseClass) const;

};
