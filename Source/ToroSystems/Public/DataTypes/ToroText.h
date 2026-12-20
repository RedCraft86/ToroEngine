// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Internationalization/Text.h"
#include "Templates/UnrealTemplate.h"
#include "ToroText.generated.h"

/**
 * Localizable text with an inline rich-text preview in the Details panel.
 * Click the preview to edit the source text. At runtime, give the text to a rich-text widget
 * with the appropriate decorators to render its markup.
 *
 * Converts implicitly to and from FText in C++, preserving its localization data.
 */
USTRUCT(BlueprintType)
struct TOROSYSTEMS_API FToroText final
{
	GENERATED_BODY()

	/** Localizable text that may contain rich text markup. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Text, meta = (MultiLine = true))
	FText Text;

	FToroText() = default;

	FToroText(FText InText)
		: Text(MoveTemp(InText))
	{}

	[[nodiscard]] const FText& operator*() const
	{
		return Text;
	}

	[[nodiscard]] FText& operator*()
	{
		return Text;
	}

	FToroText& operator=(FText InText)
	{
		Text = MoveTemp(InText);
		return *this;
	}

	operator FText() const
	{
		return Text;
	}
};
