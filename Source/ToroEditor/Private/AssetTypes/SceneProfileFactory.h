// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "GameScene/SceneProfile.h"
#include "AssetTypes/ToroAssetFactory.h"
#include "SceneProfileFactory.generated.h"

UCLASS()
class USceneProfileFactory final : public UToroAssetFactory
{
	GENERATED_BODY()

	USceneProfileFactory()
	{
		bCreateNew = true;
		bUsePicker = false;
		bEditAfterNew = true;
		SupportedClass = USceneProfile::StaticClass();
	}
};
