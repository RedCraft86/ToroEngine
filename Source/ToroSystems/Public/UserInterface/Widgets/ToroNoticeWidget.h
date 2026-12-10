// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UserInterface/Bases/ToroAutoWidget.h"
#include "Layout/Margin.h"
#include "Templates/SubclassOf.h"
#include "ToroNoticeWidget.generated.h"

class UCommonTextStyle;
class UCommonBorderStyle;
class UAnimatedWidgetList;

/**
 * Displays temporary HUD notices, newest first, with a lifetime based on reading time.
 * Configure a concrete Widget Blueprint as an auto widget and bind its NoticeList.
 */
UCLASS(MinimalAPI, Abstract, Blueprintable, BlueprintType)
class UToroNoticeWidget final : public UToroAutoWidget
{
	GENERATED_BODY()

	struct FEntry final
	{
		float Lifetime = 0.0f;
		FGuid EntryId = FGuid();
		FText NoticeText = FText::GetEmpty();
	};

public:

	TOROSYSTEMS_API UToroNoticeWidget();

	/**
	 * Posts text to the HUD's notice widget.
	 * @param ExtraTime Additional seconds beyond the estimated reading time.
	 * @param bAllowConsecutiveDuplicates Allows repeating the latest active notice.
	 *        An intervening notice permits the same text again.
	 * @return Whether a notice was added. Blank text, suppressed repeats,
	 *         and an unavailable notice widget return false.
	 */
	UFUNCTION(BlueprintCallable, Category = Notice, meta = (WorldContext = ContextObject, AutoCreateRefTerm = "Text"))
	static TOROSYSTEMS_API bool AddNotice(const UObject* ContextObject,
		const FText& Text, float ExtraTime = 0.0f, bool bAllowConsecutiveDuplicates = false);

	/**
	 * Clears all notices currently posted to the HUD's notice widget.
	 */
	UFUNCTION(BlueprintCallable, Category = Notice, meta = (WorldContext = ContextObject))
	static TOROSYSTEMS_API void ClearNotices(const UObject* ContextObject);

private:

	/** Style applied to the notice text. */
	UPROPERTY(EditAnywhere, Category = Appearance)
	TSubclassOf<UCommonTextStyle> TextStyle;

	/** Style applied to the backdrop behind each notice. */
	UPROPERTY(EditAnywhere, Category = Appearance)
	TSubclassOf<UCommonBorderStyle> BorderStyle;

	/** Padding inside the backdrop around the notice text. */
	UPROPERTY(EditAnywhere, Category = Appearance)
	FMargin TextBorderPadding;

	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UAnimatedWidgetList> NoticeList;

	TArray<FEntry> Entries;

	FGuid CreateTextEntry(const FText& Text) const;
	bool AddInternal(const FText& Text, float ExtraTime, bool bAllowConsecutiveDuplicates);
	void ClearAllInternal();

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
};
