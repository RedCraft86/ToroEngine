// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "SaveGameContainers.h"
#include "Templates/UniquePtr.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SaveGameSubsystem.generated.h"

/**
 * Provides access to the global save and the current slot's data for one game instance.
 * Save operations are synchronous. Container references are valid until subsystem deinitialization.
 */
UCLASS(NotBlueprintable, BlueprintType)
class TOROSYSTEMS_API USaveGameSubsystem final : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:

	/** Returns the save game subsystem instance associated to the current game. */
	[[nodiscard]] static USaveGameSubsystem* Get(const UObject* Context);

	/** Returns the mutable container for flags, active slot selection, and metadata shared across slots. */
	FGlobalSaveContainer& GetGlobal() const;

	/** Writes the global save. Header can update the shared JSON metadata before it is written. */
	ESaveGameIOResult SaveGlobal(const TFunction<void(FJsonObject&)>& Header = nullptr) const;

	/** Loads the global save and calls Header on success. A missing file resets the global data. */
	ESaveGameIOResult LoadGlobal(const TFunction<void(const FJsonObject&)>& Header = nullptr) const;

	/** Returns the mutable container for the current slot's flags and records. */
	FSlottedSaveContainer& GetSlotted() const;

	/**
	 * Writes the current slot data to Slot, then selects it and writes the global save.
	 * Header can add custom JSON metadata to the slot. If the global write fails, the slot file has already been saved.
	 */
	ESaveGameIOResult SaveSlot(uint8 Slot = 0, const TFunction<void(FJsonObject&)>& Header = nullptr) const;

	/** Replaces the slot data and calls Header on success. A missing file clears the slot data. */
	ESaveGameIOResult LoadSlot(uint8 Slot = 0, const TFunction<void(const FJsonObject&)>& Header = nullptr) const;

	/** Reads only the slot metadata. The JSON object passed to Header is valid during the callback. */
	ESaveGameIOResult LoadSlotHeader(uint8 Slot, TFunctionRef<void(const FJsonObject&)> Header) const;

	/** Returns a delegate others can bind to that gets called before SaveSlot actually saves the slot. */
	[[nodiscard]] FSimpleMulticastDelegate::RegistrationType& OnSlotSaveRequest()
	{
		return OnSlotSaveRequestEvent;
	}

private:

	TUniquePtr<FGlobalSaveContainer> GlobalContainer;
	TUniquePtr<FSlottedSaveContainer> SlottedContainer;
	FSimpleMulticastDelegate OnSlotSaveRequestEvent;

	virtual void Deinitialize() override;
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
};
