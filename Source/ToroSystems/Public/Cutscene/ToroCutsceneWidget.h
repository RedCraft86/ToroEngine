// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UObject/WeakObjectPtrTemplates.h"
#include "UserInterface/Bases/ToroMenuWidget.h"
#include "ToroCutsceneWidget.generated.h"

class UCommonButtonBase;
class UToroRichTextBlock;
class UCutsceneSubsystem;

/**
 * Displays subtitles for the active cutscene and offers a skip confirmation
 * while the sequence is skippable.
 */
UCLASS(MinimalAPI, Abstract, Blueprintable, BlueprintType)
class UToroCutsceneWidget final : public UToroMenuWidget
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UToroCutsceneWidget();

	/** Adds the configured cutscene widget to the HUD, or returns null on failure. */
	static TOROSYSTEMS_API UToroCutsceneWidget* Push(const UObject* ContextObject);

private:

	/** Opens the skip confirmation when the active cutscene can be skipped. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> SkipButton;

	/** Displays the current subtitle as rich text. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UToroRichTextBlock> SubtitleText;

	/** Holds the subtitle display and collapses when the subtitle is blank. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UWidget> SubtitleWrapper;

	bool bSkipping = false;
	float TickInterval = 0.0f;
	TWeakObjectPtr<UCutsceneSubsystem> CutsceneSystem;

	void RequestSkipCutscene();
	void SkipCutscene(int32 Value);
	void OnSubtitlesChanged(const FText& Text) const;

	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	virtual bool NativeOnHandleBackAction() override;
	virtual void NativeOnDeactivated() override;
	virtual void NativeOnActivated() override;
};
