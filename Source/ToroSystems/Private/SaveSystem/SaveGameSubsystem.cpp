// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "SaveSystem/SaveGameSubsystem.h"
#include "Kismet/GameplayStatics.h"

USaveGameSubsystem* USaveGameSubsystem::Get(const UObject* Context)
{
	const UGameInstance* GI = UGameplayStatics::GetGameInstance(Context);
	return IsValid(GI) ? GI->GetSubsystem<USaveGameSubsystem>() : nullptr;
}

FGlobalSaveContainer& USaveGameSubsystem::GetGlobal() const
{
	checkf(GlobalContainer.IsValid(), TEXT("Attempting to access global save container before initialization"));
	return *GlobalContainer;
}

ESaveGameIOResult USaveGameSubsystem::SaveGlobal(const TFunction<void(FJsonObject&)>& Header) const
{
	return GetGlobal().Save(Header);
}

ESaveGameIOResult USaveGameSubsystem::LoadGlobal(const TFunction<void(const FJsonObject&)>& Header) const
{
	return GetGlobal().Load(Header);
}

FSlottedSaveContainer& USaveGameSubsystem::GetSlotted() const
{
	checkf(SlottedContainer.IsValid(), TEXT("Attempting to access slotted save container before initialization"));
	return *SlottedContainer;
}

ESaveGameIOResult USaveGameSubsystem::SaveSlot(
	uint8 Slot, const TFunction<void(FJsonObject&)>& Header) const
{
	OnSlotSaveRequestEvent.Broadcast();

	const bool bUsingNewSlot = Slot != 0;
	const TOptional<uint8> LastSlot = GetGlobal().GetActiveSlot();
	const uint8 SlotToLoad = bUsingNewSlot ? Slot : FMath::Max<uint8>(LastSlot.Get(1), 1);
	const ESaveGameIOResult Result = GetSlotted().SaveSlot(SlotToLoad, Header);
	if (Result != ESaveGameIOResult::Success)
	{
		return Result;
	}

	if (bUsingNewSlot)
	{
		FGlobalSaveContainer& Global = GetGlobal();
		Global.SetActiveSlot(Slot);
		return Global.Save();
	}

	return Result;
}

ESaveGameIOResult USaveGameSubsystem::LoadSlot(
	uint8 Slot, const TFunction<void(const FJsonObject&)>& Header) const
{
	const TOptional<uint8> LastSlot = GetGlobal().GetActiveSlot();
	const uint8 SlotToLoad = Slot != 0 ? Slot : FMath::Max<uint8>(LastSlot.Get(1), 1);
	return GetSlotted().LoadSlot(SlotToLoad, false, Header);
}

ESaveGameIOResult USaveGameSubsystem::LoadSlotHeader(
	uint8 Slot, TFunctionRef<void(const FJsonObject&)> Header) const
{
	return GetSlotted().LoadSlot(Slot, true, [&Header](const FJsonObject& Json)
	{
		Header(Json);
	});
}

void USaveGameSubsystem::Deinitialize()
{
	GlobalContainer.Reset();
	SlottedContainer.Reset();
	Super::Deinitialize();
}

void USaveGameSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	GlobalContainer = MakeUnique<FGlobalSaveContainer>();
	SlottedContainer = MakeUnique<FSlottedSaveContainer>();
}
