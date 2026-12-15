// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UserSettingEntry.h"
#include "Utilities/ToroLogging.h"

/**
 * Provides indexed access to a setting's choices for settings interfaces.
 * Option indices are zero-based and refer to the current option list.
 */
class IUserSettingPicker
{
public:

	virtual ~IUserSettingPicker() = default;

	/** Returns the number of choices. */
	virtual int32 GetOptionCount() const = 0;

	/** Returns the label for an option, or empty text for an invalid index. */
	virtual FText GetOptionLabel(int32 Index) const = 0;

	/** Returns the current option index, or INDEX_NONE when no option matches or the picker is unavailable. */
	virtual int32 GetSelectedIndex() const = 0;

	/** Selects a valid option when the picker is available. */
	virtual void SelectIndex(int32 Index) const = 0;

	/** Returns whether reset is available and the current value differs from its default. */
	virtual bool CanResetSelection() const = 0;

	/** Resets the setting when the underlying entry supports reset. */
	virtual void ResetSelection() const = 0;
};

/**
 * Presents a typed setting as a list of labeled options.
 * Configure value equality before adding options to control duplicate detection and selection matching.
 */
template<typename T>
class TUserSettingPicker final : public TUserSettingValueEntry<TUserSettingPicker<T>, T>, public IUserSettingPicker
{
	struct FOption
	{
		T Value;
		FText Label;
	};

public:

	explicit TUserSettingPicker(const FName& InKey)
		: TUserSettingValueEntry<TUserSettingPicker<T>, T>(InKey)
	{
		this->Metadata.Type = EUserSettingEntryType::Picker;
	}

	/** Adds a labeled option unless an equal value already exists. */
	TUserSettingPicker& Option(T Value, FText Label)
	{
		if (Options.ContainsByPredicate([this, &Value](const FOption& Existing)
		{
			return this->AreValuesEqual(Existing.Value, Value);
		}))
		{
			TORO_LOG(Error, TEXT("Option with label %s already exist. New entry ignored."), *Label.ToString());
		}
		else
		{
			Options.Add(FOption{MoveTemp(Value), MoveTemp(Label)});
		}

		return *this;
	}

	/** Replaces the options in array order, generating labels with MakeLabel and keeping the first of equal values. */
	TUserSettingPicker& FromArray(const TArray<T>& Values, TFunctionRef<FText(const T&)> MakeLabel)
	{
		Options.Empty();
		Options.Reserve(Values.Num());
		for (const T& Value : Values)
		{
			Option(Value, MakeLabel(Value));
		}

		return *this;
	}

	virtual int32 GetOptionCount() const override
	{
		return Options.Num();
	}

	virtual FText GetOptionLabel(int32 Index) const override
	{
		return Options.IsValidIndex(Index) ? Options[Index].Label : FText::GetEmpty();
	}

	virtual int32 GetSelectedIndex() const override
	{
		if (!this->IsAvailable())
		{
			return INDEX_NONE;
		}

		const T Current = this->GetValue();
		return Options.IndexOfByPredicate([this, &Current](const FOption& Option)
		{
			return this->AreValuesEqual(Option.Value, Current);
		});
	}

	virtual void SelectIndex(int32 Index) const override
	{
		if (Options.IsValidIndex(Index) && this->IsAvailable())
		{
			const T Value = Options[Index].Value;
			this->SetValue(Value);
		}
	}

	virtual bool CanResetSelection() const override
	{
		return this->CanReset() && this->DiffersFromDefault();
	}

	virtual void ResetSelection() const override
	{
		this->ResetValue();
	}

	virtual const IUserSettingPicker* AsSelection() const override
	{
		return this;
	}

private:

	TArray<FOption> Options;
};
