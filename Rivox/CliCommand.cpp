/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	CliCommand.cpp
 * Date		Created: 11.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		CLI commands parser
 *****************************************************************************/

#include "Core/Debug.h"

#include "CliCommand.h"

CliCommand::CliCommand()
{

}

CliCommand::~CliCommand()
{

}

/// <summary>
/// Parsing the input commands to the program
/// </summary>
/// <param name="argc"></param>
/// <param name="argv"></param>
/// <returns></returns>
CliCommandArgument CliCommand::Parse(int argc, char* argv[])
{
	if (argc < 2)
	{
		Debug::PrintWarning("Skip parsing entered commands because arguments < 2!");
		return CliCommandArgument{ .type = CliCommandType::Unknown, .argument = "" };
	}

	// Parse
	CliCommandArgument result = {};

	std::string cmd = argv[1];
	if (cmd == "build")
	{
		result.type = CliCommandType::Build;
	}
	else if (cmd == "run")
	{
		result.type = CliCommandType::Run;
	}
	else if (cmd == "create-project")
	{
		result.type = CliCommandType::CreateProject;

		if (argc >= 3)
			result.argument = argv[2];
	}
	else if (cmd == "version")
	{
		result.type = CliCommandType::Version;
	}
	
	return result;
}


