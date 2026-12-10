// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Layout/Margin.h"
#include "Blueprint/UserWidget.h"
#include "AnimatedWidgetList.generated.h"

class USizeBox;

/**
 * Displays a vertical list of widgets with animated insertion and removal.
 * Entries are appended at the bottom. Keep the returned IDs to query or remove individual entries.
 * An entry stops appearing in queries as soon as removal starts.
 */
UCLASS(MinimalAPI, NotBlueprintable, BlueprintType, NotPlaceable)
class UAnimatedWidgetList final : public UUserWidget
{
	GENERATED_BODY()

	struct FEntry final
	{
		bool bMeasured = false;
		bool bAnimating = true;
		float StartHeight = 0.0f;
		float TargetHeight = 0.0f;
		float ElapsedTime = 0.0f;
		TWeakObjectPtr<USizeBox> SizeBox;
		FGuid EntryId = FGuid::NewGuid();
	};

public:

	TOROSYSTEMS_API UAnimatedWidgetList(const FObjectInitializer& ObjectInitializer);

	/**
	 * Appends a widget using its desired height. The widget must have no panel parent.
	 * Remove it through RemoveEntry to detach it after the exit animation.
	 * @param bAddAtTop Adds the entry to the start of the list rather than the end.
	 * @return The entry ID, or an invalid ID if the widget cannot be added.
	 */
	UFUNCTION(BlueprintCallable, Category = WidgetList)
	TOROSYSTEMS_API FGuid AddEntry(UWidget* InWidget, bool bAddAtTop = false);

	/** Starts the entry's exit animation. Unknown IDs are ignored. */
	UFUNCTION(BlueprintCallable, Category = WidgetList)
	TOROSYSTEMS_API void RemoveEntry(const FGuid& InGuid);

	/** Replaces OutEntries with the current entry IDs in insertion order. */
	UFUNCTION(BlueprintPure, Category = WidgetList)
	TOROSYSTEMS_API void GetAllEntries(TArray<FGuid>& OutEntries);

	/** Returns whether the given ID identifies a current entry. */
	UFUNCTION(BlueprintPure, Category = WidgetList)
	[[nodiscard]] TOROSYSTEMS_API bool HasEntry(const FGuid& InGuid) const;

	/** Returns whether the list has any current entries. */
	UFUNCTION(BlueprintPure, Category = WidgetList)
	[[nodiscard]] TOROSYSTEMS_API bool HasAnyEntries() const;

	/**
	 * Returns the widget supplied to AddEntry, or nullptr if the entry is unavailable.
	 * An entry becomes unavailable as soon as its exit animation starts.
	 * @param bGetWrapper Returns the list-owned USizeBox that controls the row animation instead.
	 */
	UFUNCTION(BlueprintPure, Category = WidgetList)
	[[nodiscard]] TOROSYSTEMS_API UWidget* GetEntryWidget(const FGuid& InGuid, bool bGetWrapper = false) const;

private:

	/** Padding around the content within each entry. */
	UPROPERTY(EditAnywhere, Category = Appearance)
	FMargin EntryPadding = FMargin(0.0f, 2.0f);

	/** Duration of each entry or exit animation in seconds. */
	UPROPERTY(EditAnywhere, Category = Appearance, meta = (ClampMin = 0.05f, UIMin = 0.05f))
	float EntryTime = 0.2f;

	/** Whether entry animations should also fade the widget entry. */
	UPROPERTY(EditAnywhere, Category = Appearance)
	bool bFadeEntry = true;

	TArray<FEntry> Entries;

	virtual bool Initialize() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
};
