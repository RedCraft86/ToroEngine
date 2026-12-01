// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "DataAssets/ToroDatabase.h"
#include "AssetTypes/ToroAssetFactory.h"
#include "ToroDatabaseFactory.generated.h"

UCLASS(MinimalAPI)
class UToroDatabaseFactory final : public UToroAssetFactory
{
	GENERATED_BODY()

	UToroDatabaseFactory()
	{
		bCreateNew = true;
		bUsePicker = true;
		bEditAfterNew = true;
		SupportedClass = UToroDatabase::StaticClass();
	}
};
