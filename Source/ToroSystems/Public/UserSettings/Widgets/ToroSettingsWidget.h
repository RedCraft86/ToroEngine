// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Containers/Set.h"
#include "Styling/SlateTypes.h"
#include "Templates/UniquePtr.h"
#include "Templates/SubclassOf.h"
#include "Templates/SharedPointer.h"
#include "DataTypes/Accumulators.h"
#include "UObject/WeakObjectPtrTemplates.h"
#include "UserInterface/Bases/ToroMenuWidget.h"
#include "UserSettings/Registration/UserSettingMetadata.h"
#include "ToroSettingsWidget.generated.h"

class UTextBlock;
class UPanelWidget;
class UCommonTextButton;
class UCommonButtonBase;
class UCommonButtonStyle;
class UCommonAnimatedSwitcher;
class UUserSettingsManager;
class UToroSettingPickerRow;
class UToroSettingSliderRow;
class UToroSettingActionRow;
class UToroSettingHeaderRow;
class UToroSettingRowWidget;
class FUserSettingsRegistry;
class FUserSettingSection;
class FUserSettingPage;
class FUserSettingEntry;

/**
 * Blueprint base for Toro's settings menu. Builds tabs and rows from the configured registry
 * and displays details for the active page or hovered row.
 */
UCLASS(MinimalAPI, Abstract, Blueprintable, BlueprintType)
class UToroSettingsWidget final : public UToroMenuWidget
{
	GENERATED_BODY()

	friend class UToroSettingRowWidget;

public:

	TOROSYSTEMS_API UToroSettingsWidget();

	/** Opens the configured settings menu on the player's HUD. Returns the widget added to screen. */
	UFUNCTION(BlueprintCallable, Category = UserInterface,
		DisplayName = "Push Settings Menu", meta = (WorldContext = ContextObject))
	static TOROSYSTEMS_API UToroSettingsWidget* Push(const UObject* ContextObject);

private:

	/** Style applied to each expandable settings section. */
	UPROPERTY(EditAnywhere, Category = Appearance)
	FExpandableAreaStyle SectionAreaStyle;

	/** Button style for the generated page tabs. */
	UPROPERTY(EditAnywhere, Category = "Appearance|TabButton")
	TSubclassOf<UCommonButtonStyle> TabStyle;

	/** Padding for each generated page tab. */
	UPROPERTY(EditAnywhere, Category = "Appearance|TabButton")
	FMargin TabPadding;

	/** Widget class used for section headings. */
	UPROPERTY(EditAnywhere, Category = Widget, meta = (AllowAbstract = false))
	TSubclassOf<UToroSettingHeaderRow> HeaderRowClass;

	/** Widget class used for settings actions. */
	UPROPERTY(EditAnywhere, Category = Widget, meta = (AllowAbstract = false))
	TSubclassOf<UToroSettingActionRow> ActionRowClass;

	/** Widget class used for numeric slider entries. */
	UPROPERTY(EditAnywhere, Category = Widget, meta = (AllowAbstract = false))
	TSubclassOf<UToroSettingSliderRow> SliderRowClass;

	/** Widget class used for entries with discrete choices. */
	UPROPERTY(EditAnywhere, Category = Widget, meta = (AllowAbstract = false))
	TSubclassOf<UToroSettingPickerRow> PickerRowClass;

	/** Required button that applies the current settings and closes the menu. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> CloseButton;

	/** Required panel that receives the generated page tabs. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UPanelWidget> TabContainer;

	/** Required switcher that displays the active settings page. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UCommonAnimatedSwitcher> PageContainer;

	/** Required text widget for the active page or hovered row title. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UTextBlock> MetaLabelText;

	/** Required text widget for the active page or hovered row description. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UTextBlock> MetaDescText;

	/** Required text widget for the active page or hovered row impact rating. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UTextBlock> MetaImpactText;

	TUniquePtr<FUserSettingsRegistry> Registry;
	TWeakObjectPtr<UUserSettingsManager> UserSettings;
	TArray<TWeakObjectPtr<UCommonTextButton>> TabButtons;
	TArray<TWeakObjectPtr<UToroSettingRowWidget>> SettingRows;
	TSharedPtr<TArrayAccumulator<FUserSettingMetadata>> MetadataStack;

	void ClearRows();
	void BuildMenu();
	UWidget* AddPage(const FUserSettingPage* Page, TSet<FName>& MissingRowClasses);
	UWidget* AddSection(const FUserSettingSection* Section, TSet<FName>& MissingRowClasses);
	UWidget* AddEntry(const FUserSettingEntry* Entry, TSet<FName>& MissingRowClasses);

	void OnCloseClicked();
	void OnTabClicked(int32 Index) const;
	void OnPageChanged(UWidget* Page, int32 Index) const;
	void OnMetadataChanged() const;

	virtual bool NativeOnHandleBackAction() override;
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
};
