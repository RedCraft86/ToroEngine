// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Kismet/BlueprintFunctionLibrary.h"
#include "ToroCVarLibrary.generated.h"

class IConsoleVariable;

/**
 * Reads and writes registered console variables by name.
 * Setters use the variable's current priority, bounded by SetByScalability and SetByConsole.
 * A setter returns true when it finds the variable and submits the value to Unreal.
 */
UCLASS(MinimalAPI, NotBlueprintable, NotBlueprintType)
class UToroCVarLibrary final : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	/** Sets the named console variable from a Boolean value. */
	UFUNCTION(BlueprintCallable, Category = ConsoleVariables, DisplayName = "Set Console Variable (Bool)")
	static TOROCORE_API UPARAM(DisplayName = "Success") bool SetCVarBool(const FString& Name, bool bValue);

	/** Sets the named console variable from an integer value. */
	UFUNCTION(BlueprintCallable, Category = ConsoleVariables, DisplayName = "Set Console Variable (Int)")
	static TOROCORE_API UPARAM(DisplayName = "Success") bool SetCVarInt(const FString& Name, int32 Value);

	/** Sets the named console variable from a floating-point value. */
	UFUNCTION(BlueprintCallable, Category = ConsoleVariables, DisplayName = "Set Console Variable (float)")
	static TOROCORE_API UPARAM(DisplayName = "Success") bool SetCVarFloat(const FString& Name, float Value);

	/** Sets the named console variable from a string value. */
	UFUNCTION(BlueprintCallable, Category = ConsoleVariables, DisplayName = "Set Console Variable (String)")
	static TOROCORE_API UPARAM(DisplayName = "Success") bool SetCVarString(const FString& Name, const FString& Value);

	/** Reads the variable as a Boolean or returns bDefault if the name cannot be resolved. */
	UFUNCTION(BlueprintPure, Category = ConsoleVariables, DisplayName = "Get Console Variable (Bool)")
	[[nodiscard]] static TOROCORE_API bool GetCVarBool(const FString& Name, bool bDefault = false);

	/** Reads the variable as an integer or returns Default if the name cannot be resolved. */
	UFUNCTION(BlueprintPure, Category = ConsoleVariables, DisplayName = "Get Console Variable (Int)")
	[[nodiscard]] static TOROCORE_API int32 GetCVarInt(const FString& Name, int32 Default = 0);

	/** Reads the variable as a float or returns Default if the name cannot be resolved. */
	UFUNCTION(BlueprintPure, Category = ConsoleVariables, DisplayName = "Get Console Variable (float)")
	[[nodiscard]] static TOROCORE_API float GetCVarFloat(const FString& Name, float Default = 0.0f);

	/** Reads the variable as a string or returns Default if the name cannot be resolved. */
	UFUNCTION(BlueprintPure, Category = ConsoleVariables, DisplayName = "Get Console Variable (String)")
	[[nodiscard]] static TOROCORE_API FString GetCVarString(const FString& Name, const FString& Default = FString());

	/** Looks up a registered console variable by name, ignoring surrounding whitespace. Returns nullptr if absent. */
	[[nodiscard]] static TOROCORE_API IConsoleVariable* FindCVar(const FString& Name);
};
