// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "ToroUserWidget.h"
#include "ToroMenuWidget.generated.h"

UCLASS(Abstract, MinimalAPI, Blueprintable, BlueprintType, NotPlaceable)
class UToroMenuWidget : public UToroUserWidget
{
	GENERATED_BODY()

public:

	UToroMenuWidget();

protected:

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Activation|Input")
	FUIInputConfig InputConfig;

	UPROPERTY(EditAnywhere, Category = Activation)
	bool bPausesGame;

	TOROSYSTEMS_API virtual void NativeOnActivated() override;
	TOROSYSTEMS_API virtual void NativeOnDeactivated() override;
	TOROSYSTEMS_API virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;

private:

	void UpdatePauseRequest() const;
};
