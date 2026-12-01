// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Engine/DataAsset.h"
#include "ToroDataAsset.generated.h"

/**
 * Base class for ToroEngine data assets with editor hooks for refreshing derived data and validating asset contents.
 */
UCLASS(MinimalAPI, Abstract, NotBlueprintable, BlueprintType, PrioritizeCategories = (Asset))
class UToroDataAsset : public UDataAsset
{
	GENERATED_BODY()

#if WITH_EDITOR
	friend class FTBRefreshAsset;
	friend class FTBValidateAsset;

protected:

	TOROCORE_API virtual void RefreshData();
	TOROCORE_API virtual EDataValidationResult IsDataValid(FDataValidationContext& Context) const override;
#endif
};
