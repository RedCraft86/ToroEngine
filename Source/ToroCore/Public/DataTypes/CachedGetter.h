// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "CoreMinimal.h"
#include "Templates/Function.h"
#include "UObject/UObjectGlobals.h"

/**
 * Resolves a UObject on demand and caches it without keeping it alive.
 * Use on the game thread. A missing or invalid object is retried on the next lookup.
 * The callback's captures must remain valid whenever the getter is called.
 */
template<typename T>
class TCachedGetter final
{
	static_assert(TIsDerivedFrom<T, UObject>::Value, "T must derive from UObject.");

	TFunction<T*()> Getter;
	TWeakObjectPtr<T> Cache;

public:

	TCachedGetter(const TCachedGetter&) = delete;
	TCachedGetter& operator=(const TCachedGetter&) = delete;

	/** Default constructor initializing a null getter. Internal use only. */
	TCachedGetter()
		: Getter(nullptr)
	{}

	/** Stores a bound callback for later lookup. Construction does not invoke it. */
	TCachedGetter(TFunction<T*()> InGetter)
		: Getter(MoveTemp(InGetter)), Cache(nullptr)
	{}

	[[nodiscard]] T& operator*()
	{
		return *GetChecked();
	}

	[[nodiscard]] T* operator->()
	{
		return GetChecked();
	}

	/** Returns whether the weak cache currently points to a valid object. */
	[[nodiscard]] FORCEINLINE bool IsCached() const
	{
		return Cache.IsValid();
	}

	/** Runs the callback and replaces the cached value. Returns nullptr if no valid object is found. */
	[[nodiscard]] T* Fetch()
	{
		checkf(Getter, TEXT("TCachedGetter::Fetch called without a getter."));
		Cache = Getter();
		return Cache.Get();
	}

	/** Returns the cached object if valid, otherwise fetches it. May return nullptr. */
	[[nodiscard]] T* Get()
	{
		return IsCached() ? Cache.Get() : Fetch();
	}

	/** Requires a valid object and asserts if lookup fails. */
	[[nodiscard]] T* GetChecked()
	{
		T* Ptr = Get();
		checkf(::IsValid(Ptr), TEXT("TCachedGetter's getter could not get the object."));
		return Ptr;
	}

	/** Discards the cached result so the next lookup runs the callback again. */
	FORCEINLINE void Reset()
	{
		Cache.Reset();
	}
};
