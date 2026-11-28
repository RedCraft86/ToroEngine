// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Libraries/ToroCVarLibrary.h"
#include "HAL/IConsoleManager.h"

namespace
{
	constexpr EConsoleVariableFlags MinPriority = ECVF_SetByScalability;
	constexpr EConsoleVariableFlags MaxPriority = ECVF_SetByConsole;

	template<typename T>
	bool SetConsoleVar(const FString& InName, const T& InValue)
	{
		if (IConsoleVariable* CVar = UToroCVarLibrary::FindCVar(InName))
		{
			CVar->SetWithCurrentPriority(InValue, NAME_None, MaxPriority, MinPriority);
			return true;
		}
		return false;
	}
}

bool UToroCVarLibrary::SetCVarBool(const FString& Name, bool bValue)
{
	return SetConsoleVar(Name, bValue);
}

bool UToroCVarLibrary::SetCVarInt(const FString& Name, int32 Value)
{
	return SetConsoleVar(Name, Value);
}

bool UToroCVarLibrary::SetCVarFloat(const FString& Name, float Value)
{
	return SetConsoleVar(Name, Value);
}

bool UToroCVarLibrary::SetCVarString(const FString& Name, const FString& Value)
{
	return SetConsoleVar(Name, *Value);
}

bool UToroCVarLibrary::GetCVarBool(const FString& Name, bool bDefault)
{
	const IConsoleVariable* CVar = FindCVar(Name);
	return CVar ? CVar->GetBool() : bDefault;
}

int32 UToroCVarLibrary::GetCVarInt(const FString& Name, int32 Default)
{
	const IConsoleVariable* CVar = FindCVar(Name);
	return CVar ? CVar->GetInt() : Default;
}

float UToroCVarLibrary::GetCVarFloat(const FString& Name, float Default)
{
	const IConsoleVariable* CVar = FindCVar(Name);
	return CVar ? CVar->GetFloat() : Default;
}

FString UToroCVarLibrary::GetCVarString(const FString& Name, const FString& Default)
{
	const IConsoleVariable* CVar = FindCVar(Name);
	return CVar ? CVar->GetString() : Default;
}

IConsoleVariable* UToroCVarLibrary::FindCVar(const FString& Name)
{
	if (const FString Trimmed = Name.TrimStartAndEnd(); !Trimmed.IsEmpty())
	{
		return IConsoleManager::Get().FindConsoleVariable(*Trimmed);
	}
	return nullptr;
}
