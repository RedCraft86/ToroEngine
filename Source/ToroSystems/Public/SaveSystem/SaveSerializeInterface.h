// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UObject/Interface.h"
#include "SaveSerializeInterface.generated.h"

/**
 * Lets an object prepare for and respond to serialization of its SaveGame properties.
 * These hooks run during record capture and restore, including operations on in-memory saves.
 */
UINTERFACE(MinimalAPI)
class USaveSerializeInterface : public UInterface
{
	GENERATED_BODY()
};

class TOROSYSTEMS_API ISaveSerializeInterface
{
	GENERATED_BODY()

protected:

	/** Runs before SaveGame properties are serialized. bLoading is true when restoring a record. */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = SaveSystem)
	void PreSerialize(bool bLoading);

	/**
	 * Runs after the SaveGame property pass. bLoading is true when restoring a record.
	 * The event can run after a serialization error, when some properties may already have been applied.
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = SaveSystem)
	void PostSerialize(bool bLoading);

public:

	/** Dispatches PreSerialize if Target is valid and implements this interface. */
	static void PreSerialize(UObject* Target, bool bLoading);

	/** Dispatches PostSerialize if Target is valid and implements this interface. */
	static void PostSerialize(UObject* Target, bool bLoading);
};
