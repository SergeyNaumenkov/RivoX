/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	Debug.h
 * Date		Created: 13.06.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Shared Debug class. In Release build is off
 *****************************************************************************/

#pragma once

#include <windows.h>
#include <format>
#include <string>

class Debug
{
public:
	template<typename... Args>
	static void PrintMessage(std::string str, Args&&... args)
	{
		// Format string
		auto formattedString = std::vformat(str, std::make_format_args(args...));

		// send to system console
		Print(formattedString, LogLevel::Message);
	}

	template<typename... Args>
	static void PrintWarning(std::string str, Args&&... args)
	{
		// Format string
		auto formattedString = std::vformat(str, std::make_format_args(args...));

		// send to system console
		Print(formattedString, LogLevel::Warning);
	}

	template<typename... Args>
	static void PrintError(std::string str, Args&&... args)
	{
		// Format string
		auto formattedString = std::vformat(str, std::make_format_args(args...));

		// send to system console
		Print(formattedString, LogLevel::Error);
	}

private:

	enum class LogLevel
	{
		Message,
		Warning,
		Error
	};

	static void Print(const std::string finalString, LogLevel level)
	{
		if(level == LogLevel::Warning)
			printf("\033[33m");
		else if (level == LogLevel::Error)
			printf("\033[31m");

		printf("[%s]: %s\n", LogLevelToString(level).c_str(), finalString.c_str());

		// Reset color 
		printf("\033[0m");
	}

	static std::string LogLevelToString(LogLevel level)
	{
		switch (level)
		{
		case Debug::LogLevel::Message:
			return "Message";
		case Debug::LogLevel::Warning:
			return "Warning";
		case Debug::LogLevel::Error:
			return "Error";
		default:
			return "Message";
		}
	}
};