// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "AssetDefinitionDefault.h"
#include "ToroAssetDefinition.generated.h"

/**
 * Base asset definition for ToroDataAssets in the editor.
 * Override the asset class and display name for each concrete asset type.
 * The default Content Browser presentation uses the ToroEngine category and a green asset color.
 */
UCLASS(MinimalAPI, Abstract, NotBlueprintable, NotBlueprintType)
class UToroAssetDefinition : public UAssetDefinitionDefault
{
	GENERATED_BODY()

protected:

	TOROEDITOR_API virtual TConstArrayView<FAssetCategoryPath> GetAssetCategories() const override;
	TOROEDITOR_API virtual TSoftClassPtr<UObject> GetAssetClass() const override;

	TOROEDITOR_API virtual FLinearColor GetAssetColor() const override;
	TOROEDITOR_API virtual FText GetAssetDisplayName() const override;
	TOROEDITOR_API virtual FText GetAssetDescription(const FAssetData& Asset) const override;
	TOROEDITOR_API virtual const FSlateBrush* GetIconBrush(
		const FAssetData& InAssetData, const FName InClassName) const override;
	TOROEDITOR_API virtual const FSlateBrush* GetThumbnailBrush(
		const FAssetData& InAssetData, const FName InClassName) const override;
};
