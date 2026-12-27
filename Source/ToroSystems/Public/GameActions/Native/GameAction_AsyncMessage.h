// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "AsyncMessageId.h"
#include "GameActions/GameActionBase.h"
#include "StructUtils/InstancedStruct.h"
#include "GameAction_AsyncMessage.generated.h"

/**
 * Queues an async gameplay message in the world supplied when the action is initialized.
 * An invalid message ID or unavailable message system skips the broadcast.
 */
UCLASS(MinimalAPI, NotBlueprintable, DisplayName = "Async Message")
class UGameAction_AsyncMessage final : public UGameActionBase
{
	GENERATED_BODY()

public:

	TOROSYSTEMS_API UGameAction_AsyncMessage();

private:

	/** Identifies the message to broadcast. */
	UPROPERTY(EditAnywhere, Category = Settings)
	FAsyncMessageId MessageId;

	/** Optional struct data sent with the message. */
	UPROPERTY(EditAnywhere, Category = Settings)
	FInstancedStruct Payload;

	virtual void Trigger(UObject* Instigator) override;
};
