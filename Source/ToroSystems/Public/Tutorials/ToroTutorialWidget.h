// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Layout/Margin.h"
#include "Containers/Map.h"
#include "GameplayTagContainer.h"
#include "Templates/SubclassOf.h"
#include "UObject/WeakObjectPtrTemplates.h"
#include "UserInterface/Bases/ToroMenuWidget.h"
#include "ToroTutorialWidget.generated.h"

class UImage;
class UScrollBox;
class UTextBlock;
class URichTextBlock;
class UCommonButtonBase;
class UCommonTextButton;
class UCommonButtonStyle;
class UWidgetAnimation;

/**
 * Pauses gameplay while the player browses unlocked tutorials.
 * Selects the requested tutorial on activation, or the first available entry.
 */
UCLASS(MinimalAPI, Abstract, Blueprintable, BlueprintType)
class UToroTutorialWidget final : public UToroMenuWidget
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UToroTutorialWidget();

	/** Adds the configured tutorial menu to the player's HUD, or returns null on failure. */
	UFUNCTION(BlueprintCallable, Category = UserInterface,
		DisplayName = "Push Tutorial Menu", meta = (WorldContext = ContextObject))
	static TOROSYSTEMS_API UToroTutorialWidget* Push(const UObject* ContextObject);

private:

	/** Padding applied to each generated tutorial button. */
	UPROPERTY(EditDefaultsOnly, Category = Tutorials)
	FMargin EntryButtonPadding;

	/** Style applied to the generated tutorial buttons. */
	UPROPERTY(EditDefaultsOnly, Category = Tutorials)
	TSubclassOf<UCommonButtonStyle> EntryButtonStyle;

	/** Scrollable list of unlocked tutorial buttons. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UScrollBox> EntryContainer;

	/** Holds the optional tutorial image. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UWidget> ImageWrapper;

	/** Displays the selected tutorial's image. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UImage> DisplayImage;

	/** Displays the selected tutorial's name. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UTextBlock> TitleText;

	/** Displays the selected tutorial's rich-text instructions. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<URichTextBlock> BodyText;

	/** Closes the tutorial menu. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> CloseButton;

	/** Plays when the tutorial details update. */
	UPROPERTY(Transient, meta = (BindWidgetAnim))
	TObjectPtr<UWidgetAnimation> UpdateAnim;

	TWeakObjectPtr<UCommonTextButton> SelectedButton;
	TMap<FGameplayTag, TWeakObjectPtr<UCommonTextButton>> EntryButtons;

	void OnCloseClicked();
	void OnOptionClicked(UCommonTextButton* Option);

	virtual void NativeConstruct() override;
	virtual void NativeOnActivated() override;
};
