// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "DetailsPanels/ToroClassCustomization.h"

bool FToroClassCustomization::IsPrimaryCustomization() const
{
	const FPropertyEditorModule* Module = FModuleManager::GetModulePtr<FPropertyEditorModule>(TEXT("PropertyEditor"));
	if (!Module)
	{
		return false;
	}

	const auto& Layouts = Module->GetClassNameToDetailLayoutNameMap();
	for (const UClass* Class = CustomizingClass; Class; Class = Class->GetSuperClass())
	{
		const FName ClassName = Class->GetFName();
		const FDelegateHandle* RegisteredHandle = RegisteredEntries.Find(ClassName);
		const FDetailLayoutCallback* Current = Layouts.Find(ClassName);
		if (RegisteredHandle && Current && Current->DetailLayoutDelegate.GetHandle() == *RegisteredHandle)
		{
			return RegisteredClassName == ClassName;
		}
	}
	return false;
}

void FToroClassCustomization::CustomizeDetails(const TSharedPtr<IDetailLayoutBuilder>& DetailBuilder)
{
	WeakBuilder.Reset();
	bIsTemplateObject = false;
	CustomizingClass = nullptr;
	if (!DetailBuilder.IsValid())
	{
		return;
	}

	bool bIsTemplate = false;
	UClass* SelectedClass = nullptr;
	TArray<TWeakObjectPtr<UObject>> Objects;
	DetailBuilder->GetObjectsBeingCustomized(Objects);
	for (const TWeakObjectPtr<UObject>& Object : Objects)
	{
		// Check validity and whether template customization is enabled
		if (!Object.IsValid() || (!bCustomizeTemplate && Object->IsTemplate()))
		{
			return;
		}

		if (!SelectedClass)
		{
			SelectedClass = Object->GetClass();
			bIsTemplate = Object->IsTemplate();
		}
		else if (SelectedClass != Object->GetClass() || bIsTemplate != Object->IsTemplate())
		{
			// Disallow mixed classes or a mix of templates and instances.
			return;
		}
	}

	if (!SelectedClass)
	{
		return;
	}

	WeakBuilder = DetailBuilder;
	CustomizingClass = SelectedClass;
	bIsTemplateObject = bIsTemplate;

	IDetailCustomization::CustomizeDetails(DetailBuilder);
}
