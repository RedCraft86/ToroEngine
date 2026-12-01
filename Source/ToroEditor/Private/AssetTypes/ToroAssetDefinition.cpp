// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "AssetTypes/ToroAssetDefinition.h"
#include "DataAssets/ToroDataAsset.h"

TConstArrayView<FAssetCategoryPath> UToroAssetDefinition::GetAssetCategories() const
{
	static const TArray Categories { FAssetCategoryPath(INVTEXT("ToroEngine")) };
	return Categories;
}

TSoftClassPtr<UObject> UToroAssetDefinition::GetAssetClass() const
{
	return UToroDataAsset::StaticClass();
}

FLinearColor UToroAssetDefinition::GetAssetColor() const
{
	return FLinearColor::Green;
}

FText UToroAssetDefinition::GetAssetDisplayName() const
{
	return INVTEXT("Unknown Asset");
}

FText UToroAssetDefinition::GetAssetDescription(const FAssetData&) const
{
	return FText::GetEmpty();
}

const FSlateBrush* UToroAssetDefinition::GetIconBrush(const FAssetData&, const FName) const
{
	return nullptr;
}

const FSlateBrush* UToroAssetDefinition::GetThumbnailBrush(const FAssetData&, const FName) const
{
	return nullptr;
}
