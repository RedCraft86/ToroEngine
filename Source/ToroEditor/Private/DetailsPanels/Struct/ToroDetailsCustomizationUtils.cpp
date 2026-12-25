// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "DetailsPanels/Struct/ToroDetailsCustomizationUtils.h"
#include "PropertyCustomizationHelpers.h"
#include "IPropertyUtilities.h"

TSharedRef<SWidget> ToroDetailsCustomizationUtils::CreateArrayEntryButtons(
	TWeakPtr<IPropertyUtilities> Utilities, TSharedPtr<IPropertyHandleArray> Array, uint32 Index)
{
	uint32 NumElements = 0;
	if (Array->GetNumElements(NumElements) != FPropertyAccess::Success)
	{
		return SNullWidget::NullWidget;
	}

	return SNew(SHorizontalBox)
		+SHorizontalBox::Slot()
		.HAlign(HAlign_Left)
		.AutoWidth()
		[
			PropertyCustomizationHelpers::MakeDeleteButton(
				FSimpleDelegate::CreateLambda([Utilities, Array, Index]()
				{
					if (Array.IsValid())
					{
						if (Array->DeleteItem(Index) == FPropertyAccess::Success && Utilities.IsValid())
						{
							Utilities.Pin()->RequestForceRefresh();
						}
					}
				}),
				INVTEXT("Delete Entry")
			)
		]
		+SHorizontalBox::Slot()
		.HAlign(HAlign_Left)
		.AutoWidth()
		[
			PropertyCustomizationHelpers::MakeCustomButton(FAppStyle::GetBrush("Icons.ArrowUp"),
				FSimpleDelegate::CreateLambda([Utilities, Array, Index]()
				{
					if (Array.IsValid() && Index > 0)
					{
						if (Array->MoveElementTo(Index, Index - 1) == FPropertyAccess::Success
							&& Utilities.IsValid())
						{
							Utilities.Pin()->RequestForceRefresh();
						}
					}
				}),
				INVTEXT("Move Up"),
				Index > 0
			)
		]
		+SHorizontalBox::Slot()
		.HAlign(HAlign_Left)
		.AutoWidth()
		[
			PropertyCustomizationHelpers::MakeCustomButton(FAppStyle::GetBrush("Icons.ArrowDown"),
				FSimpleDelegate::CreateLambda([Utilities, Array, Index, NumElements]()
				{
					if (Array.IsValid() && Index < NumElements - 1)
					{
						if (Array->MoveElementTo(Index, Index + 1) == FPropertyAccess::Success
							&& Utilities.IsValid())
						{
							Utilities.Pin()->RequestForceRefresh();
						}
					}
				}),
				INVTEXT("Move Down"),
				Index < NumElements - 1
			)
		];
}
