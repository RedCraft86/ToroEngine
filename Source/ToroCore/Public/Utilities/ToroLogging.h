// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Class.h"
#include "UObject/CoreReflectedTypeAccessors.h"

TOROCORE_API DECLARE_LOG_CATEGORY_EXTERN(LogToroEngine, All, All)

namespace ToroEngine::Logging
{
	/** Severity of a Toro log message. Fatal terminates execution. */
	enum Verbosity
	{
		Info,
		Warning,
		Error,
		Fatal
	};

	TOROCORE_API void Log(Verbosity Verbosity, const FString& Message);
	TOROCORE_API FString LogPosition(const FString& File, int32 Line);

	template<typename EnumType>
	FString EnumToString(EnumType Value)
	{
		const int64 ValueAsInt = static_cast<int64>(Value);
		if constexpr (requires { FString(LexToString(Value)); })
		{
			return FString(LexToString(Value));
		}
		else if constexpr (requires { ::StaticEnum<EnumType>(); })
		{
			if (const UEnum* Enum = ::StaticEnum<EnumType>())
			{
				const FString Name = Enum->GetNameStringByValue(ValueAsInt);
				if (!Name.IsEmpty())
				{
					return Name;
				}
			}
		}

		return LexToString(ValueAsInt);
	}
}

/** Logs a printf-style TCHAR format string with the source filename and line of the call. */
#define TORO_LOG(Level, ...) \
	::ToroEngine::Logging::Log( \
		::ToroEngine::Logging::Verbosity::Level, \
		::ToroEngine::Logging::LogPosition(TEXT(__FILE__), __LINE__) + FString::Printf(__VA_ARGS__))
