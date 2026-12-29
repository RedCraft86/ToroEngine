// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "GameFlagTypes.h"
#include "Containers/Map.h"
#include "Delegates/Delegate.h"
#include "GameplayTagContainer.h"
#include "DataTypes/RequestSet.h"
#include "Templates/SharedPointer.h"
#include "UObject/WeakObjectPtrTemplates.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GameFlagSubsystem.generated.h"

class USaveGameSubsystem;

DECLARE_MULTICAST_DELEGATE_ThreeParams(FOnGameFlagChangedNative, FGameplayTag, EGameFlagScope, bool);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnGameFlagChanged, FGameplayTag, Flag, EGameFlagScope, Scope, bool, bAdded);

/**
 * Tracks gameplay-tag flags for a game instance across Session, Global Save, and Slot Save.
 * A Session flag stays present while at least one live owner holds it.
 * Global flag changes are saved immediately. Slot flag changes are written with the slot save.
 * A failed global write is logged and the flag change remains in memory.
 */
UCLASS(NotBlueprintable, BlueprintType)
class TOROSYSTEMS_API UGameFlagSubsystem final : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:

	/** Mask containing all queryable scopes. */
	static constexpr int32 AllFlagScopes = static_cast<int32>(
		EGameFlagScope::Session | EGameFlagScope::GlobalSave | EGameFlagScope::SlotSave
	);

	/** Returns the flag subsystem for the current game instance, or nullptr if unavailable. */
	[[nodiscard]] static UGameFlagSubsystem* Get(const UObject* Context);

	/** Adds a flag in one scope. For Session, the calling object owns the request. */
	UFUNCTION(BlueprintCallable, Category = GameFlags, meta = (DefaultToSelf = Context))
	static bool AddGameFlag(const UObject* Context, FGameplayTag Flag,
		EGameFlagScope Scope = EGameFlagScope::Session);

	/** Clears a flag in one scope. For Session, releases the calling object's request. */
	UFUNCTION(BlueprintCallable, Category = GameFlags, meta = (DefaultToSelf = Context))
	static bool ClearGameFlag(const UObject* Context, FGameplayTag Flag,
		EGameFlagScope Scope = EGameFlagScope::Session);

	/** Returns whether any selected scope holds the flag. Defaults to all scopes. */
	UFUNCTION(BlueprintPure, Category = GameFlags, meta = (WorldContext = Context))
	static bool HasGameFlag(const UObject* Context, FGameplayTag Flag,
		UPARAM(meta = (Bitmask, BitmaskEnum = "/Script/ToroSystems.EGameFlagScope")) int32 Scope = 7);

	/**
	 * Evaluates the flag match rule for the current game instance.
	 * Returns false if the subsystem is unavailable or no scopes are selected.
	 */
	UFUNCTION(BlueprintPure, Category = GameFlags, meta = (WorldContext = Context))
	static bool CheckGameFlags(const UObject* Context,
		const TSet<FGameplayTag>& FlagsToCheck, EGameFlagCheckType CheckType,
		UPARAM(meta = (Bitmask, BitmaskEnum = "/Script/ToroSystems.EGameFlagScope")) int32 Scope = 7);

	/** Adds a flag in a scope. Session requires a live Owner. Returns true if a flag or owner request was added. */
	UFUNCTION(BlueprintCallable, Category = GameFlags, meta = (DefaultToSelf = Owner))
	bool AddFlag(FGameplayTag Flag, EGameFlagScope Scope = EGameFlagScope::Session, const UObject* Owner = nullptr);

	/** Clears a flag in a scope. Session requires a live Owner. Returns true if a flag or owner request was removed. */
	UFUNCTION(BlueprintCallable, Category = GameFlags, meta = (DefaultToSelf = Owner))
	bool ClearFlag(FGameplayTag Flag, EGameFlagScope Scope = EGameFlagScope::Session, const UObject* Owner = nullptr);

	/** Returns whether any selected scope holds the flag. An empty mask matches nothing. */
	UFUNCTION(BlueprintPure, Category = GameFlags)
	bool HasFlag(FGameplayTag Flag,
		UPARAM(meta = (Bitmask, BitmaskEnum = "/Script/ToroSystems.EGameFlagScope")) int32 Scope = 7) const;

	/**
	 * Evaluates the match rule with each flag counted as present if any selected scope holds it.
	 * With selected scopes, an empty flag set passes IncludeAll and ExcludeAny.
	 * A zero scope mask always returns false.
	 */
	UFUNCTION(BlueprintPure, Category = GameFlags)
	bool CheckFlags(const TSet<FGameplayTag>& FlagsToCheck, EGameFlagCheckType CheckType,
		UPARAM(meta = (Bitmask, BitmaskEnum = "/Script/ToroSystems.EGameFlagScope")) int32 Scope = 7) const;

	/** Registers listeners for flag presence changes within a scope, including Session owner expiration. */
	[[nodiscard]] FORCEINLINE FOnGameFlagChangedNative::RegistrationType& OnFlagChanged()
	{
		return OnFlagChangedEvent;
	}

private:

	/** Fires when a flag becomes present or absent within a scope. */
	UPROPERTY(BlueprintAssignable, DisplayName = "On Flag Changed", meta = (AllowPrivateAccess = true))
	FOnGameFlagChanged OnFlagChangedBP;
	FOnGameFlagChangedNative OnFlagChangedEvent;

	TWeakObjectPtr<USaveGameSubsystem> SaveSystem;
	TMap<FGameplayTag, TSharedRef<FRequestSet>> SessionFlags;

	bool ProcessFlagChanged(bool bChanged, FGameplayTag Flag, EGameFlagScope Scope, bool bAdded) const;
	void OnSessionRequestsChanged(FGameplayTag Flag);
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
};
