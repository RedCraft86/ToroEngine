// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UserInterface/Bases/ToroMenuWidget.h"
#include "ToroCutsceneWidget.generated.h"

class UCommonButtonBase;
class UToroRichTextBlock;
class UCutsceneSubsystem;

UCLASS(MinimalAPI, Abstract, Blueprintable, BlueprintType)
class UToroCutsceneWidget final : public UToroMenuWidget
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UToroCutsceneWidget();

	static TOROSYSTEMS_API UToroCutsceneWidget* Push(const UObject* ContextObject);

private:

	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> SkipButton;

	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UToroRichTextBlock> SubtitleText;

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
};
