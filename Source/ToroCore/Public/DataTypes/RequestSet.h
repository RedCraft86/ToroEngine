// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "CoreMinimal.h"
#include "UObject/UObjectGlobals.h"

/**
 * Tracks distinct requests by UObject identity without keeping the requesters alive.
 * Expired requests are pruned after garbage collection or when cleanup runs explicitly.
 * Use on the game thread. Pass bDiscrete to suppress notification for a mutation.
 */
class FRequestSet final : public TSharedFromThis<FRequestSet>
{
	FDelegateHandle GCHandle;
	FSimpleMulticastDelegate OnChangedEvent;
	TSet<TWeakObjectPtr<const UObject>> InnerSet;

	FRequestSet() = default;

	void Initialize()
	{
		if (!GCHandle.IsValid())
		{
			GCHandle = FCoreUObjectDelegates::GetPostGarbageCollect().AddSP(
				AsShared(), &FRequestSet::Cleanup, false
			);
		}
	}

	bool CleanupInternal()
	{
		bool bChanged = false;
		for (auto It = InnerSet.CreateIterator(); It; ++It)
		{
			if (!It->IsValid())
			{
				It.RemoveCurrent();
				bChanged = true;
			}
		}
		return bChanged;
	}

	void BroadcastChanged()
	{
		// A listener may release the last external owner during the broadcast.
		const TSharedRef<FRequestSet> KeepAlive = AsShared();
		OnChangedEvent.Broadcast();
	}

public:

	FRequestSet(const FRequestSet&) = delete;
	FRequestSet& operator=(const FRequestSet&) = delete;

	~FRequestSet()
	{
		if (GCHandle.IsValid())
		{
			FCoreUObjectDelegates::GetPostGarbageCollect().Remove(GCHandle);
		}
	}

	/** Creates an empty request set with shared ownership. */
	[[nodiscard]] static TSharedRef<FRequestSet> Make()
	{
		TSharedRef<FRequestSet> NewSet = MakeShareable(new FRequestSet());
		return NewSet;
	}

	[[nodiscard]] FORCEINLINE const TSet<TWeakObjectPtr<const UObject>>& operator*() const
	{
		return InnerSet;
	}

	/** Registers listeners for membership changes, including automatic removal after garbage collection. */
	[[nodiscard]] FORCEINLINE FSimpleMulticastDelegate::RegistrationType& OnChanged()
	{
		return OnChangedEvent;
	}

	/** Returns the number of stored requests, including expired entries awaiting cleanup. */
	[[nodiscard]] FORCEINLINE int32 Num() const
	{
		return InnerSet.Num();
	}

	/** Returns whether there are no stored requests. */
	[[nodiscard]] FORCEINLINE bool IsEmpty() const
	{
		return InnerSet.IsEmpty();
	}

	/** Returns whether the requester has an entry in the set. */
	[[nodiscard]] FORCEINLINE bool Contains(const UObject* Requester) const
	{
		return InnerSet.Contains(Requester);
	}

	/** Adds a valid requester. Returns false if it is invalid or already present. */
	bool Add(const UObject* Requester, bool bDiscrete = false)
	{
		if (!IsValid(Requester) || Contains(Requester))
		{
			return false;
		}

		Initialize();
		InnerSet.Add(Requester);
		CleanupInternal();
		if (!bDiscrete)
		{
			BroadcastChanged();
		}

		return true;
	}

	/** Removes a valid requester. Returns false if it is invalid or absent. */
	bool Remove(const UObject* Requester, bool bDiscrete = false)
	{
		if (!IsValid(Requester) || !Contains(Requester))
		{
			return false;
		}

		InnerSet.Remove(Requester);
		CleanupInternal();
		if (!bDiscrete)
		{
			BroadcastChanged();
		}

		return true;
	}

	/** Removes all requests. Pass bShrink to release the set's allocated storage. */
	void Clear(bool bShrink, bool bDiscrete = false)
	{
		const bool bAlreadyEmpty = IsEmpty();
		if (bShrink)
		{
			InnerSet.Empty();
		}
		else
		{
			InnerSet.Reset();
		}

		if (!bDiscrete && !bAlreadyEmpty)
		{
			BroadcastChanged();
		}
	}

	/** Removes expired requests and, unless discrete, notifies listeners if any were removed. */
	void Cleanup(bool bDiscrete = false)
	{
		if (CleanupInternal() && !bDiscrete)
		{
			BroadcastChanged();
		}
	}
};
