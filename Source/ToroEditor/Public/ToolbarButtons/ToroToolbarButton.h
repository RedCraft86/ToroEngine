// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "ToolMenus.h"
#include "Utilities/ToroLogging.h"

/**
 * Base for editor toolbar buttons registered through ToolMenus.
 * Supply a unique, preferably module-qualified name and configure the target menu and section in the subclass.
 */
class TOROEDITOR_API FToroToolbarButton : public TSharedFromThis<FToroToolbarButton>
{
	static inline TMap<FName, TSharedPtr<FToroToolbarButton>> RegisteredEntries = {};

public:

	virtual ~FToroToolbarButton() = default;

	/**
	 * Schedules a default-constructible button for registration when ToolMenus is ready.
	 * Returns its entry name, or NAME_None if its name or placement is invalid or the name is already registered.
	 */
	template<typename ButtonType>
	static FName Register()
	{
		static_assert(TIsDerivedFrom<ButtonType, FToroToolbarButton>::Value,
			"ButtonType must derive from FToroToolbarButton");

		TSharedPtr<FToroToolbarButton> Button = MakeShared<ButtonType>();
		if (Button->GetFName().IsNone())
		{
			TORO_LOG(Warning, TEXT("Attempting to register a button with an invalid name."));
			Button.Reset();
			return NAME_None;
		}

		if (Button->MenuHook.IsNone() || Button->SectionName.IsNone())
		{
			TORO_LOG(Warning, TEXT("Cannot register button %s with menu %s and section %s; both must be valid."),
				*Button->GetName(), *Button->MenuHook.ToString(), *Button->SectionName.ToString());
			Button.Reset();
			return NAME_None;
		}

		if (RegisteredEntries.Contains(Button->GetFName()))
		{
			TORO_LOG(Warning, TEXT("Toolbar button for %s already exists."), *Button->GetName());
			Button.Reset();
			return NAME_None;
		}

		RegisteredEntries.Add(Button->GetFName(), Button);
		UToolMenus::RegisterStartupCallback(FSimpleMulticastDelegate::FDelegate::CreateSP(
			Button.ToSharedRef(), &FToroToolbarButton::Register
		));

		TORO_LOG(Info, TEXT("Registered toolbar button: %s"), *Button->GetName());
		return Button->GetFName();
	}

	/** Cancels pending registrations and removes entries registered through this helper. */
	static void UnregisterAll()
	{
		for (TPair<FName, TSharedPtr<FToroToolbarButton>>& Entry : RegisteredEntries)
		{
			if (Entry.Value.IsValid())
			{
				Entry.Value->Unregister();
				Entry.Value.Reset();

				TORO_LOG(Info, TEXT("Unregistered toolbar button: %s"), *Entry.Key.ToString());
			}
		}
		RegisteredEntries.Empty();
	}

	/** Returns the ToolMenus entry name. */
	FORCEINLINE FName GetFName() const
	{
		return Name;
	}

	/** Returns the ToolMenus entry name as text. */
	FORCEINLINE FString GetName() const
	{
		return Name.ToString();
	}

	/** Supplies the icon used when building the toolbar entry. */
	virtual FSlateIcon GetSlateIcon();

protected:

	FName Name = NAME_None;
	FText Label = FText::GetEmpty();
	FText Tooltip = FText::GetEmpty();
	FName MenuHook = NAME_None;
	FName SectionName = NAME_None;
	bool bConditional = false;
	bool bRegistered = false;

	FToroToolbarButton(const FName& InName)
		: Name(InName)
	{}

	virtual void Register();
	virtual void Unregister();
	virtual void BuildButtonEntry(FToolMenuSection& Section);
	virtual bool ShouldShowEntry(const FToolMenuContext& Context) const;
	virtual void Execute(const FToolMenuContext& Context) = 0;
};
