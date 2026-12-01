// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UObject/Class.h"
#include "Modules/ModuleManager.h"
#include "Utilities/ToroLogging.h"
#include "Concepts/StaticStructProvider.h"
#include "IPropertyTypeCustomization.h"
#include "PropertyEditorModule.h"
#include "PropertyHandle.h"

/** Looks up Member on the local StructHandle using the reflected struct type. Returns a null handle if absent. */
#define GET_STRUCT_PROPERTY(Struct, Member) \
	StructHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(Struct, Member))

/** Looks up Member on StructHandle using STRUCT_NAME as the reflected struct type. */
#define GET_STRUCT_PROPERTY_NS(Member) \
	GET_STRUCT_PROPERTY(STRUCT_NAME, Member)

/** Declares VarName as the child handle and marks it hidden from the default Details layout if valid. */
#define GET_STRUCT_PROPERTY_VAR(Struct, Member, VarName) \
	TSharedPtr<IPropertyHandle> VarName = GET_STRUCT_PROPERTY(Struct, Member); \
	if (VarName.IsValid() && VarName->IsValidHandle()) { VarName->MarkHiddenByCustomization(); }

/** Declares and hides the child handle as in GET_STRUCT_PROPERTY_VAR, using STRUCT_NAME as the reflected struct type. */
#define GET_STRUCT_PROPERTY_VAR_NS(Member, VarName) \
	GET_STRUCT_PROPERTY_VAR(STRUCT_NAME, Member, VarName)

/**
 * Base for Details panel customizations of reflected structs.
 * Call the base customization hook before forwarding struct metadata to child properties.
 * Forwarding gives instance metadata precedence over declared metadata.
 */
class TOROEDITOR_API FToroStructCustomization : public IPropertyTypeCustomization
{
	static inline TSet<FName> RegisteredEntries = {};

public:

	/**
	 * Registers a default-constructible customization for the given reflected struct.
	 * Returns the struct name on success, or NAME_None if the name is invalid or already registered by this helper.
	 */
	template<typename Customization, typename Struct>
	static FName Register()
	{
		static_assert(TIsDerivedFrom<Customization, FToroStructCustomization>::Value,
			"Customization must derive from FToroStructCustomization");

		static_assert(TModels<CStaticStructProvider, Struct>::Value,
			"Struct must be a USTRUCT");

		FPropertyEditorModule& ModulePtr = FModuleManager
			::LoadModuleChecked<FPropertyEditorModule>(TEXT("PropertyEditor"));

		const FName EntryName = Struct::StaticStruct()->GetFName();
		if (EntryName.IsNone())
		{
			TORO_LOG(Warning, TEXT("Attempting to register with an invalid struct."));
			return NAME_None;
		}

		if (RegisteredEntries.Contains(EntryName))
		{
			TORO_LOG(Warning, TEXT("Struct customization for %s already exists."), *EntryName.ToString());
			return NAME_None;
		}

		RegisteredEntries.Add(EntryName);
		ModulePtr.RegisterCustomPropertyTypeLayout(EntryName, FOnGetPropertyTypeCustomizationInstance::CreateLambda(
			[]() -> TSharedRef<IPropertyTypeCustomization>
			{
				return MakeShared<Customization>();
			}
		));

		TORO_LOG(Info, TEXT("Registered struct customization: %s"), *EntryName.ToString());
		return EntryName;
	}

	/** Removes layouts registered through this helper. Call during editor module shutdown. */
	static void UnregisterAll()
	{
		if (FPropertyEditorModule* ModulePtr = FModuleManager
			::GetModulePtr<FPropertyEditorModule>(TEXT("PropertyEditor")))
		{
			for (const FName& Entry : RegisteredEntries)
			{
				ModulePtr->UnregisterCustomPropertyTypeLayout(Entry);
				TORO_LOG(Info, TEXT("Unregistered struct customization: %s"), *Entry.ToString());
			}
		}
		RegisteredEntries.Empty();
	}

protected:

	TWeakPtr<IPropertyHandle> WeakStructHandle;

	/**
	 * Copies metadata from the customized struct property to a child handle, with instance values taking precedence.
	 * Call after the base customization hook captures the struct handle. Invalid handles are ignored.
	 */
	void ForwardMetadata(const TSharedPtr<IPropertyHandle>& Property) const;

	virtual void CustomizeHeader(TSharedRef<IPropertyHandle> StructHandle, FDetailWidgetRow& HeaderRow,
		IPropertyTypeCustomizationUtils& CustomizationUtils) override;

	virtual void CustomizeChildren(TSharedRef<IPropertyHandle> StructHandle, IDetailChildrenBuilder& StructBuilder,
		IPropertyTypeCustomizationUtils& CustomizationUtils) override;
};
