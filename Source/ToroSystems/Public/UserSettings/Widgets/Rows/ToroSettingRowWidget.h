// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "CommonUserWidget.h"
#include "UObject/WeakObjectPtrTemplates.h"
#include "UserSettings/Registration/UserSettingMetadata.h"
#include "ToroSettingRowWidget.generated.h"

class UTextBlock;
class UCommonButtonBase;
class UToroSettingsWidget;
class FUserSettingEntry;

/**
 * Displays a settings entry or a section heading and shows its details on hover.
 * Reset the row before its owning registry removes the entry it displays.
 */
UCLASS(MinimalAPI, Abstract, NotBlueprintable, BlueprintType, NotPlaceable)
class UToroSettingRowWidget : public UCommonUserWidget
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UToroSettingRowWidget();

	/** Detaches the row from its owner and entry and removes its hover details. */
	TOROSYSTEMS_API void Reset();

	/** Initializes a section heading from metadata. The owner must have a live settings manager. */
	TOROSYSTEMS_API void Init(UToroSettingsWidget* Owner, const FUserSettingMetadata& Metadata);

	/** Initializes the row for an existing registry entry, borrowing it until Reset(). */
	TOROSYSTEMS_API virtual void Init(UToroSettingsWidget* Owner, const FUserSettingEntry* Entry);

protected:
	
	/** Required text widget that displays the entry or section name. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UTextBlock> NameBlock;

	/** Optional button that invokes the row's reset behavior. */
	UPROPERTY(Transient, meta = (BindWidgetOptional))
	TObjectPtr<UCommonButtonBase> ResetButton;

	const FUserSettingEntry* SettingEntry = nullptr;

	UFUNCTION() void RefreshUI();
	TOROSYSTEMS_API virtual void OnRefreshUI() {}
	TOROSYSTEMS_API virtual void OnResetClicked();

	TOROSYSTEMS_API virtual void NativeConstruct() override;
	TOROSYSTEMS_API virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	TOROSYSTEMS_API virtual void NativeOnMouseEnter(const FGeometry& Geometry, const FPointerEvent& Event) override;
	TOROSYSTEMS_API virtual void NativeOnMouseLeave(const FPointerEvent& Event) override;

private:

	bool bShowingMetadata;
	bool bDanglingMetadata;
	FUserSettingMetadata EntryData;
	TWeakObjectPtr<UToroSettingsWidget> OwnerWidget;

	void SetShowMetadata(bool bHovered);
};
