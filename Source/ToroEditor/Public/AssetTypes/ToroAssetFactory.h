// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Factories/Factory.h"
#include "ToroAssetFactory.generated.h"

class UToroDataAsset;

/**
 * Base factory for creating ToroDataAssets in the editor.
 * Set SupportedClass to a Toro data asset type. Enable bUsePicker to choose a concrete
 * class within that hierarchy at creation time, or leave it disabled to create SupportedClass directly.
 * Set AssetName to customize the suggested name, which is prefixed with New.
 */
UCLASS(MinimalAPI, Abstract, NotBlueprintable, NotBlueprintType)
class UToroAssetFactory : public UFactory
{
	GENERATED_BODY()

public:

	TOROEDITOR_API UToroAssetFactory();

protected:

	bool bUsePicker;
	FString AssetName;
	TSubclassOf<UToroDataAsset> AssetClass;

	TOROEDITOR_API virtual bool ConfigureProperties() override;
	TOROEDITOR_API virtual FString GetDefaultNewAssetName() const override;
	TOROEDITOR_API virtual UObject* FactoryCreateNew(UClass* InClass, UObject* InParent,
		FName InName, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn) override;
};
