// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserInterface/Master/ToroMasterWidgetStack.h"
#include "UserInterface/Bases/ToroUserWidget.h"
#include "CommonActivatableWidget.h"

UToroMasterWidgetStack::UToroMasterWidgetStack(const FObjectInitializer& Initializer)
	: Super(Initializer)
{
}

void UToroMasterWidgetStack::RemoveWidget(UToroUserWidget* Instance)
{
	if (IsValid(Instance) && WidgetList.Contains(Instance))
	{
		Super::RemoveWidget(*Instance);
	}
}

UToroUserWidget* UToroMasterWidgetStack::AddWidget(const TSubclassOf<UToroUserWidget>& Class)
{
	if (!IsValid(Class) || Class->HasAnyClassFlags(CLASS_Abstract))
	{
		return nullptr;
	}

	return Cast<UToroUserWidget>(Super::AddWidget(Class));
}

EToroWidgetInstAddResult UToroMasterWidgetStack::AddWidget(UToroUserWidget* Instance)
{
	if (!IsValid(Instance))
	{
		return EToroWidgetInstAddResult::Invalid;
	}

	Super::AddWidgetInstance(*Instance);
	return EToroWidgetInstAddResult::Success;
}

void UToroMasterWidgetStack::OnWidgetAddedToList(UCommonActivatableWidget& AddedWidget)
{
	if (MySwitcher)
	{
		// Toss the widget onto the end of the switcher's children and transition to it immediately
		MySwitcher->AddSlot() [AddedWidget.TakeWidget()];

		SetSwitcherIndex(MySwitcher->GetNumWidgets() - 1);
	}
}
