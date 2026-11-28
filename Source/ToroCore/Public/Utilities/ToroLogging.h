// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "CoreMinimal.h"

TOROCORE_API DECLARE_LOG_CATEGORY_EXTERN(LogToroEngine, All, All)

namespace ToroLogging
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
}

/** Logs a printf-style TCHAR format string with the source filename and line of the call. */
#define TORO_LOG(Level, ...) \
	::ToroLogging::Log( \
		::ToroLogging::Verbosity::Level, \
		::ToroLogging::LogPosition(TEXT(__FILE__), __LINE__) + FString::Printf(__VA_ARGS__))
