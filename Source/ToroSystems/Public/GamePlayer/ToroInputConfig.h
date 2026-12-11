// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "InputMappingContext.h"
#include "GameWorld/ToroWorldConfig.h"
#include "ToroInputConfig.generated.h"

USTRUCT(BlueprintType)
struct TOROSYSTEMS_API FToroInputConfig final : public FToroWorldConfig
{
	GENERATED_BODY();

	FToroInputConfig();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Input)
	TSoftObjectPtr<UInputMappingContext> Mappings;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Input)
	TSoftObjectPtr<UInputAction> PauseAction;

	[[nodiscard]] static const FToroInputConfig* Get(const UObject* Context);
};