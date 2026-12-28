// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UE5Coro.h"
#include "UserInterface/Bases/ToroMenuWidget.h"
#include "ToroGameMenuWidget.generated.h"

class UTextBlock;
class UCommonButtonBase;

UCLASS(MinimalAPI, Abstract, NotBlueprintable, BlueprintType, HideDropdown)
class UToroGameMenuWidget : public UToroMenuWidget
{
	GENERATED_BODY()

protected:

	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> SettingsButton;

	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> TutorialsButton;

	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UTextBlock> VersionText;

	void HandleSettings() const;
	void HandleTutorials() const;
	UE5Coro::TCoroutine<> TransitionToLevel(TSoftObjectPtr<UWorld> Map) const;

	virtual void NativeConstruct() override;
};
