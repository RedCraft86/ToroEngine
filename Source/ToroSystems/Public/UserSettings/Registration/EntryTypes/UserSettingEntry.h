// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "CoreMinimal.h"
#include "Misc/Optional.h"
#include "Templates/Identity.h"
#include "UObject/WeakObjectPtrTemplates.h"
#include "UserSettings/Registration/UserSettingMetadata.h"

class UUserSettingsManager;
class IUserSettingPicker;

/**
 * Common interface for registered user settings. Use it to inspect an entry's key,
 * presentation metadata, availability, or optional picker interface.
 */
class FUserSettingEntry
{
public:

	/** Callback that receives the bound settings manager and the entry that invoked it. */
	template<typename ObjectType>
	using FHandler = TFunction<void(ObjectType&, const FUserSettingEntry&)>;

	FUserSettingEntry() = delete;
	FUserSettingEntry(const FUserSettingEntry&) = delete;
	FUserSettingEntry& operator=(const FUserSettingEntry&) = delete;

	explicit FUserSettingEntry(const FName& InKey)
		: Key(InKey)
	{}

	virtual ~FUserSettingEntry() = default;

	/** Returns the entry's picker interface, or nullptr for other entry types. */
	virtual const IUserSettingPicker* AsSelection() const
	{
		return nullptr;
	}

	/** Returns whether the entry can be used under its current binding and enable condition. */
	[[nodiscard]] virtual bool IsAvailable() const
	{
		return !EnabledPredicate || EnabledPredicate();
	}

	/** Returns the key used to identify this entry in the settings registry. */
	[[nodiscard]] FName GetKey() const
	{
		return Key;
	}

	/** Returns the presentation metadata owned by this entry. */
	[[nodiscard]] const FUserSettingMetadata& GetMetadata() const
	{
		return Metadata;
	}

protected:

	FName Key;
	FUserSettingMetadata Metadata;
	TFunction<bool()> EnabledPredicate;

	template<typename ObjectType>
	static TFunction<void(const FUserSettingEntry&)> MakeHandler(
		ObjectType* Object, TIdentity_T<FHandler<ObjectType>> Handler)
	{
		static_assert(TIsDerivedFrom<ObjectType, UUserSettingsManager>::Value,
			"ObjectType must derive from UUserSettingsManager");

		const TWeakObjectPtr<ObjectType> WeakObject(Object);
		return [WeakObject, Handler = MoveTemp(Handler)](const FUserSettingEntry& Entry)
		{
			ObjectType* Target = WeakObject.Get();
			if (Target && Handler)
			{
				Handler(*Target, Entry);
			}
		};
	}
};

/**
 * Provides chainable presentation and availability settings for concrete entry types.
 * Entries require a live binding and an enabled condition to be available.
 */
template<typename Derived>
class TUserSettingEntry : public FUserSettingEntry
{
public:

	explicit TUserSettingEntry(const FName& InKey)
		: FUserSettingEntry(InKey)
	{}

	/** Sets the label displayed for this entry. */
	Derived& DisplayName(FText Text)
	{
		Metadata.DisplayName = MoveTemp(Text);
		return Self();
	}

	/** Sets the explanatory text displayed for this entry. */
	Derived& Description(FText Text)
	{
		Metadata.Description = MoveTemp(Text);
		return Self();
	}

	/** Sets the impact level shown to the player. */
	Derived& Impact(EUserSettingImpact::Type Impact)
	{
		Metadata.Impact = Impact;
		return Self();
	}

	/** Sets the condition evaluated when checking availability. An empty predicate allows the entry. */
	Derived& IsEnabled(TFunction<bool()> Predicate)
	{
		EnabledPredicate = MoveTemp(Predicate);
		return Self();
	}

	[[nodiscard]] virtual bool IsAvailable() const override
	{
		return FUserSettingEntry::IsAvailable()
			&& IsValidBinding && IsValidBinding();
	}

protected:

	TFunction<bool()> IsValidBinding;

	Derived& Self()
	{
		return static_cast<Derived&>(*this);
	}
};

/**
 * Binds a typed setting to a settings manager and supports comparison and reset to a default.
 * Manager bindings are weak. An expired value binding makes the entry unavailable.
 */
template<typename Derived, typename T>
class TUserSettingValueEntry : public TUserSettingEntry<Derived>
{
public:

	/** Reads the current value from the bound manager for this entry. */
	template<typename ObjectType>
	using FGetter = TFunction<T(ObjectType&, const FUserSettingEntry&)>;

	/** Writes a supplied value to the bound manager for this entry. */
	template<typename ObjectType>
	using FSetter = TFunction<void(ObjectType&, const FUserSettingEntry&, const T&)>;

	/** Returns true when two setting values should be treated as equal. */
	using FComparator = TFunction<bool(const T&, const T&)>;

	explicit TUserSettingValueEntry(const FName& InKey)
		: TUserSettingEntry<Derived>(InKey)
	{}

	/** Sets the value used for reset and default comparison unless custom callbacks override them. */
	Derived& Default(T Value)
	{
		DefaultValue = MoveTemp(Value);
		return this->Self();
	}

	/** Sets value equality for this entry. An empty predicate uses operator==. */
	Derived& Comparator(FComparator Predicate)
	{
		CompareValues = MoveTemp(Predicate);
		return this->Self();
	}

	/** Sets a predicate that reports when the current value is at its default. */
	Derived& IsDefault(TFunction<bool()> Predicate)
	{
		IsDefaultCheck = MoveTemp(Predicate);
		return this->Self();
	}

	/** Binds a custom reset on a settings manager that takes precedence over writing the configured default. */
	template<typename ObjectType>
	Derived& BindReset(ObjectType* Object, TIdentity_T<FUserSettingEntry::FHandler<ObjectType>> Handler)
	{
		ResetHandler = FUserSettingEntry::MakeHandler(Object, MoveTemp(Handler));
		return this->Self();
	}

	/** Binds a callback on a settings manager to run after a write or custom reset. */
	template<typename ObjectType>
	Derived& BindPostWrite(ObjectType* Object, TIdentity_T<FUserSettingEntry::FHandler<ObjectType>> Handler)
	{
		PostWriteHandler = FUserSettingEntry::MakeHandler(Object, MoveTemp(Handler));
		return this->Self();
	}

	/** Binds the getter and setter callbacks to a settings manager and passes this entry to each callback. */
	template<typename ObjectType>
	Derived& BindCallbacks(ObjectType* Object,
		TIdentity_T<FGetter<ObjectType>> Getter,
		TIdentity_T<FSetter<ObjectType>> Setter)
	{
		static_assert(TIsDerivedFrom<ObjectType, UUserSettingsManager>::Value,
			"ObjectType must derive from UUserSettingsManager");

		const TWeakObjectPtr<ObjectType> WeakObject(Object);
		this->IsValidBinding = [WeakObject]() -> bool
		{
			return WeakObject.IsValid();
		};

		ReadValue = [WeakObject, Getter = MoveTemp(Getter)](const FUserSettingEntry& Entry) -> T
		{
			return WeakObject.IsValid() ? Getter(*WeakObject.Get(), Entry) : T{};
		};

		WriteValue = [WeakObject, Setter = MoveTemp(Setter)](const FUserSettingEntry& Entry, const T& Value)
		{
			if (ObjectType* Target = WeakObject.Get())
			{
				Setter(*Target, Entry, Value);
			}
		};

		return this->Self();
	}

	/** Binds a const getter with no arguments and a setter that accepts the new value. */
	template<typename ObjectType, typename GetterType, typename SetterType>
	Derived& Bind(ObjectType* Object, GetterType Getter, SetterType Setter)
	{
		static_assert(TIsDerivedFrom<ObjectType, UUserSettingsManager>::Value,
			"ObjectType must derive from UUserSettingsManager");

		return BindCallbacks<ObjectType>(Object,
			[Getter](const ObjectType& Target, const FUserSettingEntry&) -> T
			{
				return (Target.*Getter)();
			},
			[Setter](ObjectType& Target, const FUserSettingEntry&, const T& Value)
			{
				(Target.*Setter)(Value);
			}
		);
	}

	/**
	 * Reports a difference using the custom default predicate or a comparison with the configured default.
	 * Returns false when the entry is unavailable or no default check can be made.
	 */
	bool DiffersFromDefault() const
	{
		if (!this->IsAvailable())
		{
			return false;
		}

		if (IsDefaultCheck)
		{
			return !IsDefaultCheck();
		}

		return DefaultValue.IsSet() && ReadValue && !AreValuesEqual(ReadValue(*this), DefaultValue.GetValue());
	}

	/** Returns the current value, or a value-initialized T when reading is unavailable. */
	T GetValue() const
	{
		return (this->IsAvailable() && ReadValue) ? ReadValue(*this) : T{};
	}

	/** Writes the value and runs the post-write callback when the entry is available and writable. */
	void SetValue(const T& NewValue) const
	{
		if (this->IsAvailable() && WriteValue)
		{
			WriteValue(*this, NewValue);
			this->RunPostWrite();
		}
	}

	/** Returns whether the entry is available and has a custom reset or a writable default. */
	bool CanReset() const
	{
		return this->IsAvailable() && (ResetHandler || (DefaultValue.IsSet() && WriteValue));
	}

	/** Runs the configured reset when CanReset() is true. */
	void ResetValue() const
	{
		if (CanReset())
		{
			if (this->ResetHandler)
			{
				this->ResetHandler(*this);
				this->RunPostWrite();
			}
			else
			{
				SetValue(DefaultValue.GetValue());
			}
		}
	}

protected:

	FComparator CompareValues;

	TOptional<T> DefaultValue;
	TFunction<void(const FUserSettingEntry&)> ResetHandler;
	TFunction<bool()> IsDefaultCheck;

	TFunction<T(const FUserSettingEntry&)> ReadValue;
	TFunction<void(const FUserSettingEntry&, const T&)> WriteValue;
	TFunction<void(const FUserSettingEntry&)> PostWriteHandler;

	bool AreValuesEqual(const T& A, const T& B) const
	{
		return CompareValues ? CompareValues(A, B) : A == B;
	}

	void RunPostWrite() const
	{
		if (PostWriteHandler)
		{
			PostWriteHandler(*this);
		}
	}
};
