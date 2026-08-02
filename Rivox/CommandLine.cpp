/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	CommandLine.cpp
 * Date		Created: 02.08.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Parsing and processing command-line arguments
 *****************************************************************************/

#include "CommandLine.h"
#include "Core/Debug.h"

CommandLine::CommandLine()
{
}

CommandLine::~CommandLine()
{
}

/// <summary>
/// Parse input command line arguments
/// </summary>
/// <param name="argc"></param>
/// <param name="argv"></param>
/// <returns></returns>
Command CommandLine::Parse(int argc, char* argv[])
{
	if (argc < 2)
	{
		Debug::PrintError("Can't parse entered commands because arguments less then 2!");
		return { .type = CommandType::Unknown };
	}

	Command cmd = {};

	std::string inCmd = argv[1];
	if (inCmd == "build")
	{
		cmd.type = CommandType::Build;
	}
	else if (inCmd == "run")
	{
		cmd.type = CommandType::Launch;
	}
	else if (inCmd == "new")
	{
		cmd.type = CommandType::NewProject;

		int i = 2;

		// Project name
		if (i < argc)
			cmd.commandArgs.push_back(argv[i++]);

		// Another flags
		while (i < argc)
			cmd.commandArgs.push_back(argv[i++]);
	}
	else
	{
		Debug::PrintError("Unknown command!");
	}

	return cmd;
}
