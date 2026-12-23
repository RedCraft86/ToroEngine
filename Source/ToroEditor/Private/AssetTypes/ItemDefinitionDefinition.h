// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Inventory/ItemDefinition.h"
#include "AssetTypes/ToroAssetDefinition.h"
#include "ItemDefinitionDefinition.generated.h"

UCLASS()
class UItemDefinitionDefinition final : public UToroAssetDefinition
{
	GENERATED_BODY()

	virtual TSoftClassPtr<UObject> GetAssetClass() const override
	{
		return UItemDefinition::StaticClass();
	}

	virtual FText GetAssetDisplayName() const override
	{
		return NSLOCTEXT("ToroEditor", "InventoryItem", "Inventory Item");
	}

	virtual FLinearColor GetAssetColor() const override
	{
    return FLinearColor::FromSRGBColor(FColor(217, 164, 65));
	}
};
