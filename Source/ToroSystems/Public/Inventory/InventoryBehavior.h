// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Behaviors/ActorBehaviorBase.h"
#include "SaveSystem/SaveSerializeInterface.h"
#include "InventoryBehavior.generated.h"

UCLASS(NotBlueprintable, ClassGroup = (Behaviors), meta = (BlueprintSpawnableComponent))
class TOROSYSTEMS_API UInventoryBehavior final : public UActorBehaviorBase, public ISaveSerializeInterface
{
	GENERATED_BODY()

public:

};
