// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UserSettingEntry.h"

/**
 * Registers an action that a settings interface can invoke on a settings manager.
 * The manager is held weakly, so the action is unavailable after it expires.
 */
class FUserSettingAction final : public TUserSettingEntry<FUserSettingAction>
{
public:

	explicit FUserSettingAction(const FName& InKey)
		: TUserSettingEntry(InKey)
	{
		Metadata.Type = EUserSettingEntryType::Action;
	}

	/** Binds an action callback that receives the manager and this entry. */
	template<typename ObjectType>
	FUserSettingAction& BindCallback(ObjectType* Object,
		TIdentity_T<FHandler<ObjectType>> Handler)
	{
		static_assert(TIsDerivedFrom<ObjectType, UUserSettingsManager>::Value,
			"ObjectType must derive from UUserSettingsManager");

		const TWeakObjectPtr<ObjectType> WeakObject(Object);
		IsValidBinding = [WeakObject]() -> bool
		{
			return WeakObject.IsValid();
		};

		ExecuteHandler = FUserSettingEntry::MakeHandler(Object, MoveTemp(Handler));
		return *this;
	}

	/** Binds a settings manager member function that takes no arguments. */
	template<typename ObjectType, typename ExecuterType>
	FUserSettingAction& Bind(ObjectType* Object, ExecuterType Method)
	{
		static_assert(TIsDerivedFrom<ObjectType, UUserSettingsManager>::Value,
			"ObjectType must derive from UUserSettingsManager");

		return BindCallback<ObjectType>(Object,
			[Method](ObjectType& Target, const FUserSettingEntry&)
			{
				(Target.*Method)();
			}
		);
	}

	/** Invokes the bound action if the entry is available. */
	void Execute() const
	{
		if (IsAvailable() && ExecuteHandler)
		{
			ExecuteHandler(*this);
		}
	}

private:

	TFunction<void(const FUserSettingEntry&)> ExecuteHandler;
};
