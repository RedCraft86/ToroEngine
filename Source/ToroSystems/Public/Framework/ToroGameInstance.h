// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Engine/GameInstance.h"
#include "ToroGameInstance.generated.h"

/**
 * Base game instance for the ToroEngine framework.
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

	UFUNCTION(BlueprintCallable, Category = GameInstance)
	void RestartGame();

	UFUNCTION(BlueprintImplementableEvent, DisplayName = "World Begin Play")
	void ReceiveWorldBeginPlay();

	UFUNCTION(BlueprintImplementableEvent, DisplayName = "World Tick")
	void ReceiveWorldTick(float DeltaTime, bool bGamePaused);

	UFUNCTION(BlueprintImplementableEvent, DisplayName = "World End Play")
	void ReceiveWorldEndPlay();

protected:

	virtual void WorldBeginPlay();
	virtual void WorldTick(float DeltaTime, bool bGamePaused);
	virtual void WorldEndPlay();

	virtual void Init() override;
	virtual void Shutdown() override;

#if !WITH_EDITOR
private:
	class TUniquePtr<FArchive> InstanceLock;
	bool CreateInstanceLock();
	void ClearInstanceLock();
#endif
};
