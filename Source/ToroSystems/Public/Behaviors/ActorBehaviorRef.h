// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Templates/SubclassOf.h"
#include "Behaviors/ActorBehaviorBase.h"
#include "UObject/WeakObjectPtrTemplates.h"

/**
 * Describes an owner-local behavior dependency without keeping either component alive.
 * Resolving a required dependency triggers a check if no match is found.
 */
class TOROSYSTEMS_API FActorBehaviorRef
{
	friend class UActorBehaviorBase;
#if WITH_EDITOR
	friend class FActorBehaviorCustomization;
#endif
public:

	FActorBehaviorRef() = delete;
	FActorBehaviorRef(const FActorBehaviorRef&) = delete;
	FActorBehaviorRef& operator=(const FActorBehaviorRef&) = delete;

	/** Returns the requested behavior class. Subclasses satisfy the lookup. */
	[[nodiscard]] const TSubclassOf<UActorBehaviorBase>& GetClass() const
	{
		return ClassType;
	}

	/** Returns whether this dependency is marked as required. */
	[[nodiscard]] bool IsRequired() const
	{
		return bRequired;
	}

protected:

	bool bRequired;
	TSubclassOf<UActorBehaviorBase> ClassType;
	TWeakObjectPtr<const UActorBehaviorBase> Requester;
	TWeakObjectPtr<UActorBehaviorBase> Reference;

	FActorBehaviorRef(const UActorBehaviorBase* InOwner, TSubclassOf<UActorBehaviorBase> InClass, bool bInRequired)
		: bRequired(bInRequired)
		, ClassType(InClass)
		, Requester(InOwner)
	{}

	UActorBehaviorBase* Fetch() const;
	UActorBehaviorBase* Resolve();
};

/**
 * Resolves and weakly caches the first valid behavior of type T on the requester's actor.
 * Use on the game thread.
 */
template<typename T>
class TActorBehaviorRef final : public FActorBehaviorRef
{
	static_assert(TIsDerivedFrom<T, UActorBehaviorBase>::Value,
		"T must derive from UActorBehaviorBase.");

public:

	/** Creates an unbound reference that resolves to nullptr. */
	TActorBehaviorRef()
		: FActorBehaviorRef(nullptr, nullptr, false)
	{}

	/** Sets the requesting behavior. Lookup occurs on demand. */
	TActorBehaviorRef(const UActorBehaviorBase* InOwner, bool bInRequired = false)
		: FActorBehaviorRef(InOwner, T::StaticClass(), bInRequired)
	{}

	[[nodiscard]] T& operator*()
	{
		return *GetChecked();
	}

	[[nodiscard]] T* operator->()
	{
		return GetChecked();
	}

	/** Returns whether the cache holds a valid behavior. */
	[[nodiscard]] bool IsCached() const
	{
		return Reference.IsValid();
	}

	/** Returns the matching behavior. A missing optional dependency returns nullptr. */
	[[nodiscard]] T* Get()
	{
		return Cast<T>(this->Resolve());
	}

	/** Requires a matching behavior and triggers a check if lookup fails. */
	[[nodiscard]] T* GetChecked()
	{
		T* RefPtr = Get();
		checkf(::IsValid(RefPtr), TEXT("TActorBehaviorRef did not resolve to any valid behavior."))
		return RefPtr;
	}

	/** Clears the cached behavior so the next lookup resolves it again. */
	FORCEINLINE void Reset()
	{
		Reference.Reset();
	}
};
