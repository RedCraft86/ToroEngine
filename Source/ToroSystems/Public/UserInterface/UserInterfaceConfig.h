// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Math/Color.h"
#include "Templates/SubclassOf.h"
#include "UObject/SoftObjectPtr.h"
#include "Utilities/ToroRuntimeSettings.h"
#include "UserInterfaceConfig.generated.h"

class UFont;
class UToroAutoWidget;
class UToroMenuWidget;
struct FSlateFontInfo;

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
	UPROPERTY(Config, EditAnywhere, Category = Widgets, NoClear, meta = (AllowAbstract = false))
	TSet<TSoftClassPtr<UToroAutoWidget>> AutoWidgets;

	/** Maps each native menu class to a concrete Widget Blueprint derived from it. */
	UPROPERTY(Config, EditAnywhere, Category = Widgets)
	TMap<TSoftClassPtr<UToroMenuWidget>, TSoftClassPtr<UToroMenuWidget>> MenuWidgets;

	/** Maps case-insensitive rich-text font aliases to font assets. */
	UPROPERTY(Config, EditAnywhere, Category = RichText, meta = (DisplayThumbnail = true))
	TMap<FName, TSoftObjectPtr<UFont>> FontNameMap;

	/**
	 * Maps case-insensitive rich-text color names to sRGB colors.
	 * This takes precendence over <c>ToroEngine::UI::Palette::ColorMap</c>'s entries.
	 */
	UPROPERTY(Config, EditAnywhere, Category = RichText, meta = (NoAlphaChannel = true))
	TMap<FName, FColor> ColorNameMap;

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

	/** Loads the font for an alias synchronously. Unknown aliases and failed loads leave the font unchanged. */
	void ResolveFont(FSlateFontInfo& InOutFont, const FString& FontKey) const;

	/**
	 * Resolves a named color, a #RGB, #RRGGBB or #RRGGBBAA hex value, or an Unreal linear-color string.
	 * Hex colors are made opaque. An unrecognized value leaves the supplied color unchanged.
	 * @return Whether a color was resolved.
	 */
	bool ResolveColor(FLinearColor& InOutColor, const FString& ColorKey) const;
};
