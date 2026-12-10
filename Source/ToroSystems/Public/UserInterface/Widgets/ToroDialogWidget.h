// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UserInterface/Bases/ToroMenuWidget.h"
#include "ToroDialogWidget.generated.h"

class UTextBlock;
class UCommonRichTextBlock;
class UCommonTextButton;
class UCommonButtonStyle;
class UPanelWidget;

DECLARE_DYNAMIC_DELEGATE_OneParam(FToroDialogReturnDelegate, int32, ButtonIndex);
DECLARE_DELEGATE_OneParam(FToroDialogReturnDelegateNative, int32);

/**
 * Presents a modal prompt using the dialog class configured in the UI settings.
 * Callbacks receive the zero-based index in the original choices array, or INDEX_NONE on Back.
 * Blank choices are omitted. Auto-selection requires a displayed choice and a delay of at least three seconds.
 */
UCLASS(MinimalAPI, Abstract, Blueprintable, BlueprintType)
class UToroDialogWidget final : public UToroMenuWidget
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UToroDialogWidget();

	/**
	 * Opens a dialog and uses the bound callback to report the result.
	 * @param bShouldPauseGame Whether to request a game pause while the dialog is active.
	 * @param AutoSelectIdx Index in Choices to select automatically. Use INDEX_NONE to disable auto-selection.
	 * @param AutoSelectTime Delay in seconds before selecting the choice.
	 * @return Whether the dialog was added to the HUD. An unbound callback also causes creation to fail.
	 */
	UFUNCTION(BlueprintCallable, Category = UserInterface, DisplayName = "Prompt Modal User Dialog",
		meta = (WorldContext = ContextObject, AutoCreateRefTerm = "TitleText, BodyText, Choices", AdvancedDisplay = 6))
	static TOROSYSTEMS_API bool Create(
		const UObject* ContextObject,
		const FText& TitleText,
		const FText& BodyText,
		const TArray<FText>& Choices,
		bool bShouldPauseGame,
		FToroDialogReturnDelegate OnClosed,
		int32 AutoSelectIdx = -1,
		float AutoSelectTime = 5.0f
	);

	/**
	 * Opens a dialog and returns a delegate for binding the result callback.
	 * @param bShouldPauseGame Whether to request a game pause while the dialog is active.
	 * @param AutoSelectIdx Index in Choices to select automatically. Use INDEX_NONE to disable auto-selection.
	 * @param AutoSelectTime Delay in seconds before selecting the choice.
	 * @return The dialog-owned delegate, or nullptr if creation fails. Bind immediately and discard the pointer.
	 */
	[[nodiscard]] static TOROSYSTEMS_API FToroDialogReturnDelegateNative::RegistrationType* Create(
		const UObject* ContextObject,
		const FText& TitleText,
		const FText& BodyText,
		const TArray<FText>& Choices,
		bool bShouldPauseGame,
		int32 AutoSelectIdx = INDEX_NONE,
		float AutoSelectTime = 5.0f
	);

private:

	/** Appearance applied to each generated choice button. */
	UPROPERTY(EditAnywhere, Category = Appearance)
	TSubclassOf<UCommonButtonStyle> ChoiceButtonStyle;

	/** Padding applied to each generated choice button. */
	UPROPERTY(EditAnywhere, Category = Appearance)
	FMargin ChoiceButtonPadding;

	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UTextBlock> TitleBlock;

	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UCommonRichTextBlock> BodyBlock;

	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UPanelWidget> ButtonContainer;

	UPROPERTY(Transient)
	TArray<TObjectPtr<UCommonTextButton>> Buttons;

	UPROPERTY(Transient)
	FToroDialogReturnDelegate BPDelegate;

	FToroDialogReturnDelegateNative NativeDelegate;

	float AutoSelectTimer = 0.0f;
	FText AutoSelectChoice = FText::GetEmpty();
	int32 AutoSelectIndex = INDEX_NONE;
	int32 SelectedIndex = INDEX_NONE;

	[[nodiscard]] static UToroDialogWidget* CreateInternal(
		const UObject* ContextObject,
		const FText& TitleText,
		const FText& BodyText,
		const TArray<FText>& Choices,
		bool bShouldPauseGame,
		int32 AutoSelectIdx,
		float AutoSelectTime
	);

	void InitializeDialog(const FText& TitleText, const FText& BodyText, const TArray<FText>& Choices);
	void SetupAutoSelection(int32 Index, float Time, const TArray<FText>& Choices);
	void OnOptionClicked(int32 Index);

	virtual bool NativeOnHandleBackAction() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
};
