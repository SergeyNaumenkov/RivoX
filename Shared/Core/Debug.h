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
		Print(formattedString, "Message");
	}

	template<typename... Args>
	static void PrintWarning(std::string str, Args&&... args)
	{
		// Format string
		auto formattedString = std::vformat(str, std::make_format_args(args...));

		// send to system console
		Print(formattedString, "Warning");
	}

	template<typename... Args>
	static void PrintError(std::string str, Args&&... args)
	{
		// Format string
		auto formattedString = std::vformat(str, std::make_format_args(args...));

		// send to system console
		Print(formattedString, "Error");
	}

protected:

	static void Print(const std::string finalString, const std::string tag)
	{
		printf("[%s]: %s\n", tag.c_str(), finalString.c_str());
	}

private:

};