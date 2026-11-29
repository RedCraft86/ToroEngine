// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "GameplayTagContainer.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Serialization/StructuredArchive.h"
#include "ToroIdentity.generated.h"

/**
 * Identifies an item by its gameplay tag group and GUID.
 * An identity is valid when both fields are valid.
 */
USTRUCT(BlueprintType)
struct TOROCORE_API FToroIdentity final
{
	GENERATED_BODY()

	/** Gameplay tag that groups related identities. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Identity)
	FGameplayTag Group;

	/** Identifier within the group. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Identity)
	FGuid Guid;

	/** Invalid identity with an empty group and an invalid GUID. */
	static const FToroIdentity Empty;

	FToroIdentity()
		: Group(FGameplayTag::EmptyTag)
		, Guid()
	{}

	/**
	 * Creates an identity with a random GUID for a valid group. An invalid group leaves the GUID unset.
	 * @param bDeterministic Derive a repeatable GUID from the group instead.
	 */
	FToroIdentity(const FGameplayTag& InGroup, bool bDeterministic = false)
		: Group(InGroup)
		, Guid()
	{
		if (InGroup.IsValid())
		{
			Guid = bDeterministic
				? FGuid::NewDeterministicGuid(InGroup.ToString())
				: FGuid::NewGuid();
		}
	}

	FToroIdentity(const FGameplayTag& InGroup, const FGuid& InGuid)
		: Group(InGroup)
		, Guid(InGuid)
	{}

	[[nodiscard]] FORCEINLINE operator bool() const
	{
		return IsValid();
	}

	[[nodiscard]] FORCEINLINE bool operator==(const FToroIdentity& Other) const
	{
		return Group == Other.Group && Guid == Other.Guid;
	}

	[[nodiscard]] FORCEINLINE bool operator!=(const FToroIdentity& Other) const
	{
		return Group != Other.Group || Guid != Other.Guid;
	}

	[[nodiscard]] FORCEINLINE friend uint32 GetTypeHash(const FToroIdentity& Identity)
	{
		return HashCombine(GetTypeHash(Identity.Group), GetTypeHash(Identity.Guid));
	}

	FORCEINLINE friend FArchive& operator<<(FArchive& Ar, FToroIdentity& Identity)
	{
		return Ar << Identity.Group << Identity.Guid;
	}

	FORCEINLINE friend void operator<<(FStructuredArchive::FSlot Slot, FToroIdentity& Identity)
	{
		FStructuredArchive::FRecord Record = Slot.EnterRecord();
		Record << SA_VALUE(TEXT("Group"), Identity.Group) << SA_VALUE(TEXT("Guid"), Identity.Guid);
	}

	FORCEINLINE bool Serialize(FArchive& Ar)
	{
		Ar << *this;
		return true;
	}

	FORCEINLINE bool Serialize(FStructuredArchive::FSlot Slot)
	{
		Slot << *this;
		return true;
	}

	/** Returns whether both the group and GUID are valid. */
	[[nodiscard]] FORCEINLINE bool IsValid() const
	{
		return Group.IsValid() && Guid.IsValid();
	}

	/** Formats the identity as Group[Guid]. */
	[[nodiscard]] FString ToString() const;

	/** Clears the group and invalidates the GUID. */
	void Invalidate();

	/**
	 * Generates a GUID while preserving the group. By default, preserves any valid GUID.
	 * @param Determinant Seed for repeatable generation. Empty or whitespace-only seeds produce a random GUID.
	 */
	void RegenerateGuid(bool bOnlyIfInvalid = true, const FString& Determinant = FString());
#if WITH_EDITOR
	bool CanEditChange(const FEditPropertyChain& PropertyChain) const;
#endif
};

template<>
struct TStructOpsTypeTraits<FToroIdentity> : TStructOpsTypeTraitsBase2<FToroIdentity>
{
	enum
	{
		WithIdenticalViaEquality = true,
		WithSerializer = true,
		WithStructuredSerializer = true,
		WithCanEditChange = true
	};
};

/**
 * Exposes identity creation, comparison, formatting, and editing to Blueprints.
 */
UCLASS(MinimalAPI, NotBlueprintable, NotBlueprintType)
class UToroIdentityLibrary final : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	/** Creates a repeatable identity for a valid tag. Returns the empty identity for an invalid tag. */
	UFUNCTION(BlueprintPure, Category = Identity)
	static FToroIdentity DeterministicIdentity(FGameplayTag Tag);

	/** Returns whether the identity has a valid group and GUID. */
	UFUNCTION(BlueprintPure, Category = Identity)
	static bool IsIdentityValid(const FToroIdentity& Identity);

	/** Returns whether both the groups and GUIDs match. */
	UFUNCTION(BlueprintPure, Category = Identity, meta = (CompactNodeTitle = "==", Keywords = "== equal"))
	static bool EqualIdentity(const FToroIdentity& A, const FToroIdentity& B);

	/** Returns whether the group or GUID differs. */
	UFUNCTION(BlueprintPure, Category = Identity, meta = (CompactNodeTitle = "!=", Keywords = "!= not equal"))
	static bool NotEqualIdentity(const FToroIdentity& A, const FToroIdentity& B);

	/** Formats the identity as Group[Guid]. */
	UFUNCTION(BlueprintPure, Category = Identity, DisplayName = "To String (ToroIdentity)",
		meta = (CompactNodeTitle = "->", BlueprintAutocast))
	static FString Conv_ToroIdentityToString(const FToroIdentity& Identity);

	/** Clears the identity's group and invalidates its GUID. */
	UFUNCTION(BlueprintCallable, Category = Identity)
	static void InvalidateIdentity(UPARAM(ref) FToroIdentity& Identity);

	/**
	 * Generates a GUID while preserving the group. By default, preserves any valid GUID.
	 * @param Determinant Seed for repeatable generation. Empty or whitespace-only seeds produce a random GUID.
	 */
	UFUNCTION(BlueprintCallable, Category = Identity)
	static void RegenerateIdentityGuid(UPARAM(ref) FToroIdentity& Identity,
		bool bOnlyIfInvalid = true, const FString& Determinant = FString());
};
