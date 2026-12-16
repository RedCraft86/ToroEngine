// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "ToroSettingRowWidget.h"
#include "ToroSettingActionRow.generated.h"

/**
 * Blueprint base for a settings row that executes a registered action.
 * Initialize it with an action entry from the registry.
 */
UCLASS(MinimalAPI, Abstract, Blueprintable, BlueprintType, NotPlaceable)
class UToroSettingActionRow final : public UToroSettingRowWidget
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API virtual void Init(UToroSettingsWidget* Owner, const FUserSettingEntry* Entry) override;

private:

	/** Required button that runs the bound action when clicked. */
	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> ExecuteButton;

	void OnExecuteClicked() const;
	virtual void OnRefreshUI() override;
	virtual void NativeConstruct() override;
};
