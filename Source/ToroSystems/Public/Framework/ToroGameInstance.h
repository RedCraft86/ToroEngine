// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#if !WITH_EDITOR
#include "Templates/UniquePtr.h"
#include "Serialization/Archive.h"
#endif
#include "Engine/GameInstance.h"
#include "ToroGameInstance.generated.h"

/**
 * Loads global save data at startup and forwards world lifecycle events to Blueprint.
 * Standalone builds use an instance lock to prevent concurrent access to save data.
 */
UCLASS(Blueprintable, BlueprintType)
class TOROSYSTEMS_API UToroGameInstance : public UGameInstance
{
	GENERATED_BODY()

	friend class AToroWorldSettings;

public:

	UToroGameInstance();

	/**
	 * Returns the context's Toro game instance, or nullptr if no matching instance exists.
	 * @param Class Optional subclass filter. Leave unset to accept any Toro game instance.
	 */
	UFUNCTION(BlueprintPure, Category = ToroEngine,
		meta = (WorldContext = ContextObject, DeterminesOutputType = Class))
	[[nodiscard]] static UToroGameInstance* GetGameInstance(
		const UObject* ContextObject, TSubclassOf<UToroGameInstance> Class);

	/** Returns the context's game instance as T, or nullptr if no compatible instance exists. */
	template<typename T = UToroGameInstance>
	[[nodiscard]] static T* Get(const UObject* Context)
	{
		static_assert(TIsDerivedFrom<T, UToroGameInstance>::Value,
			"T must derive from UToroGameInstance");
		return Cast<T>(GetGameInstance(Context, T::StaticClass()));
	}

	/** Relaunches the game with the current command line and exits this process. In PIE, ends the play session. */
	UFUNCTION(BlueprintCallable, Category = GameInstance)
	void RestartGame();

	/** Fires when a Toro world begins play, after user settings initialization. */
	UFUNCTION(BlueprintImplementableEvent, DisplayName = "World Begin Play")
	void ReceiveWorldBeginPlay();

	/** Fires each Toro world tick with the delta in seconds and the world's pause state. */
	UFUNCTION(BlueprintImplementableEvent, DisplayName = "World Tick")
	void ReceiveWorldTick(float DeltaTime, bool bGamePaused);

	/** Fires when a Toro world ends play. */
	UFUNCTION(BlueprintImplementableEvent, DisplayName = "World End Play")
	void ReceiveWorldEndPlay();

protected:

	/** Called by Toro world settings when the world begins play. */
	virtual void WorldBeginPlay();

	/** Called by Toro world settings with the tick delta in seconds and the current pause state. */
	virtual void WorldTick(float DeltaTime, bool bGamePaused);

	/** Called by Toro world settings when the world ends play. */
	virtual void WorldEndPlay();

	virtual void Init() override;
	virtual void Shutdown() override;

#if !WITH_EDITOR
private:
	TUniquePtr<FArchive> InstanceLock;
	bool CreateInstanceLock();
	void ClearInstanceLock();
#endif
};
