// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "GameActions/Native/GameAction_AsyncMessage.h"
#include "AsyncGameplayMessageSystem.h"
#include "AsyncMessageWorldSubsystem.h"

UGameAction_AsyncMessage::UGameAction_AsyncMessage()
{
}

void UGameAction_AsyncMessage::Trigger(UObject*)
{
	if (!MessageId.IsValid())
	{
		return;
	}

	const TSharedPtr<FAsyncGameplayMessageSystem> System = UAsyncMessageWorldSubsystem
		::GetSharedMessageSystem<FAsyncGameplayMessageSystem>(GetWorld());
	if (System.IsValid())
	{
		System->QueueMessageForBroadcast(MessageId, FConstStructView(Payload));
	}
}
