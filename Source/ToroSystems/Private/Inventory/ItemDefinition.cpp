// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Inventory/ItemDefinition.h"
#if WITH_EDITOR
#include "Widgets/Notifications/SNotificationList.h"
#include "Framework/Notifications/NotificationManager.h"
#include "Misc/DataValidation.h"
#include "UObject/UnrealType.h"
#include "Containers/Set.h"
#endif

float UItemDefinition::GetPriority() const
{
	float Result = Priority;
	for (const TInstancedStruct<FItemFragment>& Fragment : Fragments)
	{
		if (Fragment.IsValid())
		{
			Result += Fragment.Get().PriorityOffset;
		}
	}
	return Result;
}

bool UItemDefinition::HasFragment(const UScriptStruct* Type) const
{
	if (!Type)
	{
		return false;
	}

	for (const TInstancedStruct<FItemFragment>& Fragment : Fragments)
	{
		if (Fragment.IsValid() && Fragment.GetScriptStruct() == Type)
		{
			return true;
		}
	}

	return false;
}

#if WITH_EDITOR
void UItemDefinition::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	const FName FragmentsName = GET_MEMBER_NAME_CHECKED(UItemDefinition, Fragments);
	if (PropertyChangedEvent.GetMemberPropertyName() == FragmentsName ||
		PropertyChangedEvent.GetPropertyName() == FragmentsName)
	{
		int32 ResetCount = 0;
		TSet<const UScriptStruct*> FragmentTypes;
		for (TInstancedStruct<FItemFragment>& Fragment : Fragments)
		{
			if (const UScriptStruct* Type = Fragment.GetScriptStruct())
			{
				bool bAlreadyPresent = false;
				FragmentTypes.Add(Type, &bAlreadyPresent);
				if (bAlreadyPresent)
				{
					Fragment.Reset();
					ResetCount++;
				}
			}
		}

		if (ResetCount > 0)
		{
			FNotificationInfo Notification(FText::Format(
				NSLOCTEXT("ToroEngine", "DuplicateFragmentsReset",
					"Only one fragment of each type allowed. {0} fragment(s) have been reset."),
				ResetCount
			));
			Notification.ExpireDuration = 4.0f;
			Notification.bUseSuccessFailIcons = false;
			FSlateNotificationManager::Get().AddNotification(Notification);
		}
	}

	Super::PostEditChangeProperty(PropertyChangedEvent);
}

EDataValidationResult UItemDefinition::IsDataValid(FDataValidationContext& Context) const
{
	const EDataValidationResult Parent = Super::IsDataValid(Context);

	bool bHasErrors = false;
	if (DisplayName.IsEmptyOrWhitespace())
	{
		Context.AddError(INVTEXT("DisplayName is empty or whitespace."));
		bHasErrors = true;
	}

	TSet<const UScriptStruct*> FragmentTypes;
	for (const TInstancedStruct<FItemFragment>& Fragment : Fragments)
	{
		if (const UScriptStruct* Type = Fragment.GetScriptStruct())
		{
			bool bAlreadyPresent = false;
			FragmentTypes.Add(Type, &bAlreadyPresent);
			if (bAlreadyPresent)
			{
				Context.AddError(FText::Format(
					INVTEXT("Duplicate item fragment type: {0}."), Type->GetDisplayNameText()
				));
				bHasErrors = true;
			}
		}

		if (Fragment.IsValid() && !Fragment.Get().Validate(Context))
		{
			bHasErrors = true;
		}
	}

	return bHasErrors ? EDataValidationResult::Invalid : Parent;
}
#endif
