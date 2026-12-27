// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "CommonRichTextBlock.h"
#include "ToroRichTextBlock.generated.h"

class FActiveTimerHandle;
struct FToroRichTextRevealState;
enum class EActiveTimerReturnType : uint8;

/**
 * Rich text block with ToroEngine's inline decorator and an optional row-by-row reveal.
 * The full text is laid out before the reveal, keeping wrapping and ruby spacing stable.
 * SetText cancels the reveal and displays the supplied text immediately.
 *
 * The bundled decorator uses the <c>span</c> tag with an optional combination of these attributes.
 * Close each span with <c></></c>.
 * - <c>font</c> selects a font alias from the project's UI settings.
 * - <c>face</c> selects a typeface entry in that font, such as <c>Bold</c>.
 * - <c>size</c> sets the font size in points, with a minimum of 1.
 * - <c>color</c> accepts a named color, an opaque hex color, or an Unreal linear-color string.
 * - <c>ruby</c> places an annotation above the text using the span's font, face, and color.
 * - <c>rubyscale</c> sizes the annotation relative to the span's font size.
 *   The default is 0.5, and overrides must be greater than 0.1.
 *
 * Ordinary spans wrap like text. A ruby span and its annotation wrap as a single unit.
 */
UCLASS(MinimalAPI, NotBlueprintable, BlueprintType, PrioritizeCategories = (Appearance))
class UToroRichTextBlock final : public UCommonRichTextBlock
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UToroRichTextBlock();

	/**
	 * Replaces the current text and starts a horizontal wipe across its wrapped rows.
	 * 
	 * Place a standalone marker such as <c><p:1></c> between words or spans to pause the wipe at that position.
	 * The value is a duration in seconds and can be a decimal, such as <c><p:0.5></c>.
	 * 
	 * Markers take up no space and require no closing tag. Values below 0.1 or invalid durations add no delay.
	 * Markers inside a span or an attribute value remain literal. SkipPrinting bypasses the remaining pauses.
	 */
	UFUNCTION(BlueprintCallable, Category = Widget, meta = (AutoCreateRefTerm = "InText"))
	TOROSYSTEMS_API void PrintText(const FText& InText);

	/** Finishes the current reveal immediately, including any remaining pauses. */
	UFUNCTION(BlueprintCallable, Category = Widget)
	TOROSYSTEMS_API void SkipPrinting();

	/** Returns if the text is currently being revealed. */
	UFUNCTION(BlueprintPure, Category = Widget)
	[[nodiscard]] TOROSYSTEMS_API bool IsPrinting() const;

	TOROSYSTEMS_API virtual void SetText(const FText& InText) override;

private:

	/** Horizontal wipe speed in Slate layout units per second. */
	UPROPERTY(EditAnywhere, Category = Appearance, meta = (ClampMin = 1.0f, UIMin = 1.0f))
	float RevealSpeed = 320.0f;

	TWeakPtr<FActiveTimerHandle> PrintTimer;
	TSharedPtr<FToroRichTextRevealState> RevealState;

	void StopPrinter();
	void StartPrinter();
	EActiveTimerReturnType OnPrint(double CurrentTime, float DeltaTime);

	virtual TSharedRef<SWidget> RebuildWidget() override;
	virtual void ReleaseSlateResources(bool bReleaseChildren) override;
#if WITH_EDITOR
	virtual void OnCreationFromPalette() override;
#endif
};
