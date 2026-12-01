// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UObject/Class.h"
#include "Modules/ModuleManager.h"
#include "Utilities/ToroLogging.h"
#include "Concepts/StaticClassProvider.h"
#include "PropertyEditorModule.h"
#include "IDetailCustomization.h"
#include "DetailLayoutBuilder.h"
#include "PropertyHandle.h"

/** Looks up Member on the local DetailBuilder. Check IsValidHandle() before using the result. */
#define GET_CLASS_PROPERTY(Class, Member) \
	DetailBuilder.GetProperty(GET_MEMBER_NAME_CHECKED(Class, Member))

/** Looks up Member on DetailBuilder using CLASS_NAME as the declaring class. */
#define GET_CLASS_PROPERTY_NS(Member) \
	GET_CLASS_PROPERTY(CLASS_NAME, Member)

/** Declares VarName as a property handle and hides the default Details row if the handle is valid. */
#define GET_CLASS_PROPERTY_VAR(Class, Member, VarName) \
	TSharedRef<IPropertyHandle> VarName = GET_CLASS_PROPERTY(Class, Member); \
	if (VarName->IsValidHandle()) { VarName->MarkHiddenByCustomization(); }

/** Declares and hides the property as in GET_CLASS_PROPERTY_VAR, using CLASS_NAME as the declaring class. */
#define GET_CLASS_PROPERTY_VAR_NS(Member, VarName) \
	GET_CLASS_PROPERTY_VAR(CLASS_NAME, Member, VarName)

/**
 * Base for Details panel customizations of UObject classes.
 * Customizes selections of a single concrete class. Set bCustomizeTemplate to opt into template selections.
 */
class TOROEDITOR_API FToroClassCustomization : public IDetailCustomization
{
	static inline TMap<FName, FDelegateHandle> RegisteredEntries = {};

public:

	/**
	 * Registers a default-constructible layout and returns its class name,
	 * or NAME_None if the name is invalid or already registered.
	 */
	template<typename Customization, typename Class>
	static FName Register()
	{
		static_assert(TIsDerivedFrom<Customization, FToroClassCustomization>::Value,
			"Customization must derive from FToroClassCustomization");

		static_assert(TModels<CStaticClassProvider, Class>::Value && TIsDerivedFrom<Class, UObject>::Value,
			"Class must be a UCLASS that derive from UObject");

		FPropertyEditorModule& ModulePtr = FModuleManager
			::LoadModuleChecked<FPropertyEditorModule>(TEXT("PropertyEditor"));

		const FName EntryName = Class::StaticClass()->GetFName();
		if (EntryName.IsNone())
		{
			TORO_LOG(Warning, TEXT("Attempting to register with an invalid class."));
			return NAME_None;
		}

		if (RegisteredEntries.Contains(EntryName) || ModulePtr.GetClassNameToDetailLayoutNameMap().Contains(EntryName))
		{
			TORO_LOG(Warning, TEXT("Class customization for %s already exists."), *EntryName.ToString());
			return NAME_None;
		}

		const auto Delegate = FOnGetDetailCustomizationInstance::CreateLambda(
			[EntryName]() -> TSharedRef<IDetailCustomization>
			{
				TSharedRef<Customization> Instance = MakeShared<Customization>();
				Instance->RegisteredClassName = EntryName;
				return Instance;
			}
		);
		ModulePtr.RegisterCustomClassLayout(EntryName, Delegate);
		RegisteredEntries.Add(EntryName, Delegate.GetHandle());

		TORO_LOG(Info, TEXT("Registered class customization: %s"), *EntryName.ToString());
		return EntryName;
	}

	/** Removes layouts still owned by this helper. Call during editor module shutdown. */
	static void UnregisterAll()
	{
		if (FPropertyEditorModule* ModulePtr = FModuleManager
			::GetModulePtr<FPropertyEditorModule>(TEXT("PropertyEditor")))
		{
			for (const TPair<FName, FDelegateHandle>& Entry : RegisteredEntries)
			{
				const FDetailLayoutCallback* Current = ModulePtr->GetClassNameToDetailLayoutNameMap().Find(Entry.Key);
				if (Current && Current->DetailLayoutDelegate.GetHandle() == Entry.Value)
				{
					ModulePtr->UnregisterCustomClassLayout(Entry.Key);
					TORO_LOG(Info, TEXT("Unregistered class customization: %s"), *Entry.Key.ToString());
				}
			}
		}
		RegisteredEntries.Empty();
	}

protected:

	bool bCustomizeTemplate = false;

	bool bIsTemplateObject = false;
	UClass* CustomizingClass = nullptr;
	FName RegisteredClassName = NAME_None;
	TWeakPtr<IDetailLayoutBuilder> WeakBuilder;

	/**
	 * Returns whether this layout is the closest registered Toro customization in the selected class's hierarchy.
	 * Use this for rows that should appear only once when both base and derived layouts run.
	 */
	bool IsPrimaryCustomization() const;

	virtual void CustomizeDetails(IDetailLayoutBuilder& DetailBuilder) override = 0;

private:

	virtual void CustomizeDetails(const TSharedPtr<IDetailLayoutBuilder>& DetailBuilder) override;
};
