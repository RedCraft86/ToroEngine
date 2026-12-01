// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "DataAssets/ToroDatabase.h"
#include "AssetTypes/ToroAssetDefinition.h"
#include "ToroDatabaseDefinition.generated.h"

UCLASS(MinimalAPI)
class UToroDatabaseDefinition final : public UToroAssetDefinition
{
	GENERATED_BODY()

	virtual TSoftClassPtr<UObject> GetAssetClass() const override
	{
		return UToroDatabase::StaticClass();
	}

	virtual FText GetAssetDisplayName() const override
	{
		return NSLOCTEXT("ToroEditor", "DatabaseLabel", "Database");
	}
};
