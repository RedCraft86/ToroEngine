// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "CoreMinimal.h"
#include "Templates/Function.h"
#include "UObject/UObjectGlobals.h"

namespace ToroEngine::Private
{
	/**
	 * Shared API for accumulators that store one value per weak UObject source.
	 * Use on the game thread. Expired entries can remain until cleanup, including after garbage collection.
	 * Pass bDiscrete to suppress the change notification for a mutation.
	 */
	template<typename T>
	class TAccumulatorBase : public TSharedFromThis<TAccumulatorBase<T>>
	{
		FDelegateHandle GCHandle;
		FSimpleMulticastDelegate OnChangedEvent;

		void BroadcastChanged()
		{
			const TSharedRef<TAccumulatorBase<T>> KeepAlive = this->AsShared();
			OnChangedEvent.Broadcast();
		}

	protected:

		TAccumulatorBase() = default;

		void Initialize()
		{
			if (GCHandle.IsValid())
			{
				return;
			}

			GCHandle = FCoreUObjectDelegates::GetPostGarbageCollect().AddSP(
				this->AsShared(), &TAccumulatorBase::Cleanup, false
			);
		}

		virtual void AddInternal(const UObject* Source, const T& Value) = 0;
		virtual bool RemoveInternal(const UObject* Source) = 0;
		virtual void ClearInternal(bool bShrink) = 0;
		virtual bool CleanupInternal() = 0;

	public:

		TAccumulatorBase(const TAccumulatorBase&) = delete;
		TAccumulatorBase& operator=(const TAccumulatorBase&) = delete;

		virtual ~TAccumulatorBase()
		{
			if (GCHandle.IsValid())
			{
				FCoreUObjectDelegates::GetPostGarbageCollect().Remove(GCHandle);
			}
		}

		/** Registers listeners for value changes and removal of expired sources. */
		[[nodiscard]] FORCEINLINE FSimpleMulticastDelegate::RegistrationType& OnChanged()
		{
			return OnChangedEvent;
		}

		/** Returns the number of stored values. */
		[[nodiscard]] virtual int32 Num() const = 0;

		/** Returns whether there are no stored values. */
		[[nodiscard]] virtual bool IsEmpty() const = 0;

		/** Returns whether the source has a stored value. */
		[[nodiscard]] virtual bool Contains(const UObject* Source) const = 0;

		/** Visits stored values until the visitor returns false. The visitor must not mutate the accumulator. */
		virtual void ForEachValue(TFunctionRef<bool(const T&)> Visitor) const = 0;

		/** Replaces OutValues with copies of the stored values in visitation order. */
		void GetValues(TArray<T>& OutValues) const
		{
			OutValues.Reset(Num());
			ForEachValue([&OutValues](const T& Value)
			{
				OutValues.Add(Value);
				return true;
			});
		}

		/** Stores or replaces the value for a valid source. Returns false if the source is invalid. */
		bool Add(const UObject* Source, const T& Value, bool bDiscrete = false)
		{
			if (!IsValid(Source))
			{
				return false;
			}

			Initialize();
			AddInternal(Source, Value);
			CleanupInternal();
			if (!bDiscrete)
			{
				BroadcastChanged();
			}

			return true;
		}

		/** Removes the value for a valid source. Returns false if the source is invalid or absent. */
		bool Remove(const UObject* Source, bool bDiscrete = false)
		{
			if (!IsValid(Source))
			{
				return false;
			}

			if (RemoveInternal(Source))
			{
				CleanupInternal();
				if (!bDiscrete)
				{
					BroadcastChanged();
				}

				return true;
			}

			return false;
		}

		/** Removes all values. Pass bShrink to release allocated storage. */
		void Clear(bool bShrink, bool bDiscrete = false)
		{
			const bool bAlreadyEmpty = IsEmpty();
			ClearInternal(bShrink);

			if (!bDiscrete && !bAlreadyEmpty)
			{
				BroadcastChanged();
			}
		}

		/** Removes entries whose weak sources are no longer valid. */
		void Cleanup(bool bDiscrete = false)
		{
			if (CleanupInternal() && !bDiscrete)
			{
				BroadcastChanged();
			}
		}
	};
}

/**
 * Accumulates one value per source with map-based lookup and unspecified visitation order. Use on the game thread.
 */
template<typename T>
class TMapAccumulator final : public ToroEngine::Private::TAccumulatorBase<T>
{
	TMap<TWeakObjectPtr<const UObject>, T> InnerMap;

	TMapAccumulator() = default;

	virtual void AddInternal(const UObject* Source, const T& Value) override
	{
		InnerMap.Add(Source, Value);
	}

	virtual bool RemoveInternal(const UObject* Source) override
	{
		return InnerMap.Remove(Source) != 0;
	}

	virtual void ClearInternal(bool bShrink) override
	{
		if (bShrink)
		{
			InnerMap.Empty();
		}
		else
		{
			InnerMap.Reset();
		}
	}

	virtual bool CleanupInternal() override
	{
		bool bChanged = false;
		for (auto It = InnerMap.CreateIterator(); It; ++It)
		{
			if (!It.Key().IsValid())
			{
				It.RemoveCurrent();
				bChanged = true;
			}
		}
		return bChanged;
	}

public:

	/** Creates an empty map accumulator with shared ownership. */
	[[nodiscard]] static TSharedRef<TMapAccumulator<T>> Make()
	{
		TSharedRef<TMapAccumulator<T>> NewAccumulator = MakeShareable(new TMapAccumulator<T>());
		return NewAccumulator;
	}

	[[nodiscard]] FORCEINLINE const TMap<TWeakObjectPtr<const UObject>, T>& operator*() const
	{
		return InnerMap;
	}

	[[nodiscard]] virtual int32 Num() const override
	{
		return InnerMap.Num();
	}

	[[nodiscard]] virtual bool IsEmpty() const override
	{
		return InnerMap.IsEmpty();
	}

	[[nodiscard]] virtual bool Contains(const UObject* Source) const override
	{
		return InnerMap.Contains(Source);
	}

	virtual void ForEachValue(TFunctionRef<bool(const T&)> Visitor) const override
	{
		for (const TPair<TWeakObjectPtr<const UObject>, T>& Pair : InnerMap)
		{
			if (!Visitor(Pair.Value))
			{
				break;
			}
		}
	}
};

/**
 * Accumulates one value per source in insertion order. Use on the game thread.
 * Add replaces an existing value in place. AddLast moves it to the end.
 */
template<typename T>
class TArrayAccumulator final : public ToroEngine::Private::TAccumulatorBase<T>
{
	TArray<TPair<TWeakObjectPtr<const UObject>, T>> InnerArray;

	TArrayAccumulator() = default;

	virtual void AddInternal(const UObject* Source, const T& Value) override
	{
		for (TPair<TWeakObjectPtr<const UObject>, T>& Entry : InnerArray)
		{
			if (Entry.Key == Source)
			{
				Entry.Value = Value;
				return;
			}
		}

		InnerArray.Emplace(Source, Value);
	}

	virtual bool RemoveInternal(const UObject* Source) override
	{
		return InnerArray.RemoveAll([Source](const TPair<TWeakObjectPtr<const UObject>, T>& Pair) -> bool
		{
			return Pair.Key == Source;
		}) != 0;
	}

	virtual void ClearInternal(bool bShrink) override
	{
		if (bShrink)
		{
			InnerArray.Empty();
		}
		else
		{
			InnerArray.Reset();
		}
	}

	virtual bool CleanupInternal() override
	{
		return InnerArray.RemoveAll([](const TPair<TWeakObjectPtr<const UObject>, T>& Pair) -> bool
		{
			return !Pair.Key.IsValid();
		}) != 0;
	}

public:

	/** Creates an empty ordered accumulator with shared ownership. */
	[[nodiscard]] static TSharedRef<TArrayAccumulator<T>> Make()
	{
		TSharedRef<TArrayAccumulator<T>> NewAccumulator = MakeShareable(new TArrayAccumulator<T>());
		return NewAccumulator;
	}

	[[nodiscard]] FORCEINLINE const TArray<TPair<TWeakObjectPtr<const UObject>, T>>& operator*() const
	{
		return InnerArray;
	}

	[[nodiscard]] virtual int32 Num() const override
	{
		return InnerArray.Num();
	}

	[[nodiscard]] virtual bool IsEmpty() const override
	{
		return InnerArray.IsEmpty();
	}

	[[nodiscard]] virtual bool Contains(const UObject* Source) const override
	{
		return InnerArray.ContainsByPredicate([Source](const TPair<TWeakObjectPtr<const UObject>, T>& Pair) -> bool
		{
			return Pair.Key == Source;
		});
	}

	virtual void ForEachValue(TFunctionRef<bool(const T&)> Visitor) const override
	{
		for (const TPair<TWeakObjectPtr<const UObject>, T>& Pair : InnerArray)
		{
			if (!Visitor(Pair.Value))
			{
				break;
			}
		}
	}

	/**
	 * Appends a value for a valid source, moving its entry to the end if it already exists.
	 * Returns false for an invalid source. Emits at most one change notification.
	 */
	bool AddLast(const UObject* Source, const T& Value, bool bDiscrete = false)
	{
		if (!IsValid(Source))
		{
			return false;
		}

		const T TargetVal = Value;
		this->Remove(Source, true);
		return this->Add(Source, TargetVal, bDiscrete);
	}

	/** Returns the first stored value, or nullptr if empty. Use the pointer before mutating the accumulator. */
	const T* GetFirst() const
	{
		if (!IsEmpty())
		{
			return &InnerArray[0].Value;
		}
		return nullptr;
	}

	/** Returns the last stored value, or nullptr if empty. Use the pointer before mutating the accumulator. */
	const T* GetLast() const
	{
		if (!IsEmpty())
		{
			return &InnerArray[Num() - 1].Value;
		}
		return nullptr;
	}
};
