// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Utilities/ToroLogging.h"
#include "UObject/Stack.h"
#include "Misc/Paths.h"

DEFINE_LOG_CATEGORY(LogToroEngine)

namespace ToroEngine::Logging
{
	void Log(Verbosity Verbosity, const FString& Message)
	{
		switch (Verbosity)
		{
		case Verbosity::Info:
			UE_LOG(LogToroEngine, Display, TEXT("%s"), *Message);
			// if (!Message.IsEmpty() && FFrame::GetThreadLocalTopStackFrame())
			// {
			// 	FFrame::KismetExecutionMessage(*Message, ELogVerbosity::Display);
			// }
			break;

		case Verbosity::Warning:
			UE_LOG(LogToroEngine, Warning, TEXT("%s"), *Message);
			if (!Message.IsEmpty() && FFrame::GetThreadLocalTopStackFrame())
			{
				FFrame::KismetExecutionMessage(*Message, ELogVerbosity::Warning);
			}
			break;

		case Verbosity::Error:
			UE_LOG(LogToroEngine, Error, TEXT("%s"), *Message);
			if (!Message.IsEmpty() && FFrame::GetThreadLocalTopStackFrame())
			{
				FFrame::KismetExecutionMessage(*Message, ELogVerbosity::Error);
			}
			break;

		case Verbosity::Fatal:
			UE_LOG(LogToroEngine, Fatal, TEXT("%s"), *Message);

		default:
			checkNoEntry()
			break;
		}
	}

	FString LogPosition(const FString& File, int32 Line)
	{
		if (!File.IsEmpty() && Line > 0)
		{
			return FString::Printf(TEXT("[%s:%d] "), *FPaths::GetCleanFilename(File), Line);
		}

		return FString();
	}
}
