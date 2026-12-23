// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Inventory/InventoryConfig.h"
#include "Inventory/Widgets/ItemFragmentWidget.h"
#include "Inventory/Fragments/EquipmentItem.h"
#include "Inventory/Fragments/ReadableItem.h"

#define NATIVE_FRAGMENT_WIDGET(Class, Path) \
	FragmentWidgets.Add(Class::StaticClass(), FSoftClassPath(TEXT(Path)))

UInventoryConfig::UInventoryConfig()
	: FragmentWidgets(UItemFragmentWidget::StaticClass())
{
	NATIVE_FRAGMENT_WIDGET(UEquipmentItemWidget, "/ToroEngine/Widgets/Elements/SubWBP_EquipmentItem.SubWBP_EquipmentItem_C");
	NATIVE_FRAGMENT_WIDGET(UReadableItemWidget, "/ToroEngine/Widgets/Elements/SubWBP_ReadableItem.SubWBP_ReadableItem_C");
}

#undef NATIVE_FRAGMENT_WIDGET
