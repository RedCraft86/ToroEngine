// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Delegates/Delegate.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "ToroButtonStruct.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FToroButtonStructDelegateMulti);
DECLARE_DYNAMIC_DELEGATE(FToroButtonStructDelegateSingle);

/**
 * A triggerable action with separate native and Blueprint listener lists.
 */
USTRUCT(BlueprintType, DisplayName = "Toro Button")
struct TOROCORE_API FToroButtonStruct final
{
	GENERATED_BODY()

	[[nodiscard]] FSimpleMulticastDelegate::RegistrationType& operator*()
	{
		return OnTriggered();
	}

	/** Provides access to register or remove native listeners. */
	[[nodiscard]] FORCEINLINE FSimpleMulticastDelegate::RegistrationType& OnTriggered()
	{
		return NativeDelegate;
	}

	/** Notifies native listeners first, then Blueprint listeners. */
	void Trigger() const;

	/** Removes all native and Blueprint listeners. */
	void ClearDelegates();

private:

	friend class UToroButtonStructLibrary;

	UPROPERTY()
	FToroButtonStructDelegateMulti BPDelegate;

	FSimpleMulticastDelegate NativeDelegate;
};

/**
 * Blueprint operations for binding and triggering a Toro button.
 */
UCLASS(MinimalAPI, NotBlueprintable, NotBlueprintType)
class UToroButtonStructLibrary final : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	/** Binds a Blueprint event once. Binding the same event again has no effect. */
	UFUNCTION(BlueprintCallable, Category = Button)
	static void BindOnTriggered(UPARAM(ref) FToroButtonStruct& Target,
		const FToroButtonStructDelegateSingle& Delegate);

	/** Removes the specified Blueprint event binding if present. */
	UFUNCTION(BlueprintCallable, Category = Button)
	static void UnbindOnTriggered(UPARAM(ref) FToroButtonStruct& Target,
		const FToroButtonStructDelegateSingle& Delegate);

	/** Removes all Blueprint and native listeners from the target button. */
	UFUNCTION(BlueprintCallable, Category = Button)
	static void ClearOnTriggered(UPARAM(ref) FToroButtonStruct& Target);

	/** Notifies the target button's native listeners, then its Blueprint listeners. */
	UFUNCTION(BlueprintCallable, Category = Button)
	static void Trigger(UPARAM(ref) FToroButtonStruct& Target);
};
