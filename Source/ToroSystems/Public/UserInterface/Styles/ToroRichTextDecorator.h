// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Components/RichTextBlockDecorator.h"
#include "ToroRichTextDecorator.generated.h"

/**
 * Adds inline style overrides to a rich text block through its Decorator Classes.
 * Use the <c><span></c> tag and close with <c></></c>.
 * 
 * The <c>font</c>, <c>face</c>, <c>size</c>, and <c>color</c> attributes are optional.
 * The <c>font</c> and <c>color</c> aliases come from the project's UI settings.
 * The <c>face</c> is a typeface entry in the selected font, and <c>size</c> is in points.
 * 
 * Set <c>ruby="reading"</c> to show an annotation above the span using the same font, face, and color.
 * Set <c>rubyscale</c> to a ratio greater than 0.1 to scale the annotation relative to the span's font size.
 * The default ratio is 0.5. Ruby spans wrap as a single unit.
 */
UCLASS(MinimalAPI, NotBlueprintable, BlueprintType)
class UToroRichTextDecorator final : public URichTextBlockDecorator
{
	GENERATED_BODY()

public:

	virtual TSharedPtr<ITextDecorator> CreateDecorator(URichTextBlock* InOwner) override;
};
