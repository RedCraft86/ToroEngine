// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UE5Coro.h"
#include "ToroGameMenuWidget.h"
#include "ToroPauseWidget.generated.h"

UCLASS(MinimalAPI, Abstract, Blueprintable, BlueprintType)
class UToroPauseWidget final : public UToroGameMenuWidget
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UToroPauseWidget();

	UFUNCTION(BlueprintCallable, Category = UserInterface,
		DisplayName = "Push Pause Menu", meta = (WorldContext = ContextObject))
	static TOROSYSTEMS_API bool Push(const UObject* ContextObject);

private:

	UPROPERTY(EditAnywhere, Category = Widget)
	TSoftObjectPtr<UWorld> MainMenuLevel;

	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> ResumeButton;

	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> ReloadButton;

	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> MainMenuButton;

	void HandleResume();
	void HandleReload();
	void HandleMainMenu();
	void AcceptLevelChange(int32 Option, TSoftObjectPtr<UWorld> Map);
	UE5Coro::TCoroutine<> TransitionToLevel(const TSoftObjectPtr<UWorld>& Map) const;

	virtual void NativeConstruct() override;
	virtual bool NativeOnHandleBackAction() override;
};
