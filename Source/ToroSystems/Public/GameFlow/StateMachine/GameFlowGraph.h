// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "SMInstance.h"
#include "Nodes/States/SMStateMachineInstance.h"
#include "GameFlowGraph.generated.h"

/**
 * Root state machine node for level game flow graphs.
 * The graph editor accepts game flow states and their subclasses inside this root.
 */
UCLASS(MinimalAPI, NotBlueprintable, BlueprintType)
class UGameFlowRoot final : public USMStateMachineInstance
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UGameFlowRoot();
};

/**
 * Base class for Blueprint state machines that drive a level's game flow.
 * Assign a derived Blueprint class to the level's game flow config.
 */
UCLASS(Abstract, MinimalAPI, Blueprintable, BlueprintType)
class UGameFlowGraph final : public USMInstance
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UGameFlowGraph();
};
