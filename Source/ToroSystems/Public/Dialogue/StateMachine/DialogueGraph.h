// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "SMInstance.h"
#include "SMStateMachineInstance.h"
#include "DialogueGraph.generated.h"

/**
 * Root state machine for a dialogue graph. Contains the graph's dialogue states.
 */
UCLASS(MinimalAPI, NotBlueprintable, BlueprintType)
class UDialogueRoot final : public USMStateMachineInstance
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UDialogueRoot();
};

/**
 * Base class for dialogue graph assets. Start concrete graphs through the dialogue subsystem.
 */
UCLASS(Abstract, MinimalAPI, Blueprintable, BlueprintType)
class UDialogueGraph final : public USMInstance
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UDialogueGraph();
};
