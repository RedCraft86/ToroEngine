// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "GameFramework/HUD.h"
#include "UserInterfaceTypes.h"
#include "ToroPlayerHUD.generated.h"

class UToroUserWidget;
class UToroAutoWidget;
class UToroMasterWidget;

/**
 * Hosts ToroEngine's widget layers on the owning local player's screen.
 * The HUD attaches its master widget before Blueprint BeginPlay and adds
 * configured auto widgets afterward when the player screen is available.
 */
UCLASS(Blueprintable, BlueprintType, meta = (ChildCanTick = true))
class TOROSYSTEMS_API AToroPlayerHUD : public AHUD
{
	GENERATED_BODY()

public:

	AToroPlayerHUD();

	/**
	 * Returns the Toro player HUD, or nullptr if no matching HUD is available.
	 * @param Class Optional subclass filter. Leave unset to accept any Toro player HUD.
	 */
	UFUNCTION(BlueprintPure, Category = ToroEngine,
		meta = (WorldContext = ContextObject, DeterminesOutputType = Class))
	[[nodiscard]] static AToroPlayerHUD* GetPlayerHUD(
		const UObject* ContextObject, TSubclassOf<AToroPlayerHUD> Class);

	/** Returns the player HUD as T, or nullptr if no compatible HUD is available. */
	template<typename T = AToroPlayerHUD>
	[[nodiscard]] static T* Get(const UObject* Context)
	{
		static_assert(TIsDerivedFrom<T, AToroPlayerHUD>::Value,
			"T must derive from AToroPlayerHUD");
		return Cast<T>(GetPlayerHUD(Context, T::StaticClass()));
	}

	/** Returns whether this HUD's master widget is attached to the player screen. */
	UFUNCTION(BlueprintPure, Category = HUD)
	[[nodiscard]] bool HasMasterWidget() const;

	/** Requests removal from the owning layer when the master widget is attached. */
	UFUNCTION(BlueprintCallable, Category = HUD)
	void RemoveWidget(UToroUserWidget* Instance);

	/** Adds a widget to a layer, or returns nullptr if the master widget is unavailable or the add fails. */
	UFUNCTION(BlueprintCallable, Category = HUD)
	UToroUserWidget* AddWidget(const TSubclassOf<UToroUserWidget>& Class, EToroWidgetLayer Layer);

	/** Adds a widget instance to a layer and returns a status to indicate success or failure. */
	UFUNCTION(BlueprintCallable, Category = HUD)
	EToroWidgetInstAddResult AddWidgetInstance(UToroUserWidget* Instance, EToroWidgetLayer Layer);

	/**
	 * Returns a registered auto widget matching Class or a subclass, or nullptr if none is available.
	 * The HUD registers configured widgets after Blueprint BeginPlay. Use a concrete class to select a specific widget.
	 */
	UFUNCTION(BlueprintPure, Category = HUD, meta = (DeterminesOutputType = Class))
	[[nodiscard]] UToroAutoWidget* GetAutoWidget(TSubclassOf<UToroAutoWidget> Class) const;

	/** Returns a registered auto widget compatible with T, or nullptr if none is available. */
	template<typename T>
	[[nodiscard]] T* GetAutoWidget() const
	{
		static_assert(TIsDerivedFrom<T, UToroAutoWidget>::Value,
			"T must derive from UToroAutoWidget");
		return Cast<T>(GetAutoWidget(T::StaticClass()));
	}

protected:

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:

	UPROPERTY(Transient)
	TObjectPtr<UToroMasterWidget> MasterWidget;

	TSet<TWeakObjectPtr<UToroAutoWidget>> AutoWidgets;
};
