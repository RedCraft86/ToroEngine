// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Inventory/ItemDefinition.h"
#include "AssetTypes/ToroAssetFactory.h"
#include "ItemDefinitionFactory.generated.h"

UCLASS()
class UItemDefinitionFactory final : public UToroAssetFactory
{
	GENERATED_BODY()

	UItemDefinitionFactory()
	{
		bCreateNew = true;
		bUsePicker = false;
		bEditAfterNew = true;
		SupportedClass = UItemDefinition::StaticClass();
	}
};
