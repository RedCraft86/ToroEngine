// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "ToroUserWidget.h"
#include "GameplayTagContainer.h"
#include "UserInterface/UserInterfaceTypes.h"
#include "ToroAutoWidget.generated.h"

/**
 * Base class for widgets configured to appear automatically on the player HUD.
 * Use the Gameplay layer for widgets such as subtitles or the Overlay layer for notices.
 */
UCLASS(Abstract, MinimalAPI, Blueprintable, BlueprintType, NotPlaceable)
class UToroAutoWidget : public UToroUserWidget
{
	GENERATED_BODY()

public:

	/** Returns the HUD layer used when the widget is added automatically. */
	UFUNCTION(BlueprintPure, Category = AutoWidget)
	[[nodiscard]] EToroWidgetLayer GetAutoLayer() const
	{
		return AutoLayer;
	}

	/** Returns the world types allowed to add this widget. */
	UFUNCTION(BlueprintPure, Category = AutoWidget)
	[[nodiscard]] const FGameplayTagContainer& GetAutoWorlds() const
	{
		return AutoWorlds;
	}

protected:

	/** HUD layer this widget joins when added automatically. */
	UPROPERTY(EditAnywhere, Category = Widgets, meta = (ValidEnumValues = "Gameplay,Overlay"))
	EToroWidgetLayer AutoLayer = EToroWidgetLayer::Overlay;

	/** The kind of worlds that is allowed to auto-add this widget. Leave unset for every world. */
	UPROPERTY(EditAnywhere, Category = Widgets, meta = (Categories = "World"))
	FGameplayTagContainer AutoWorlds;
};
