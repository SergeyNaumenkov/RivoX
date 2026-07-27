/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	CliCommand.h
 * Date		Created: 11.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		CLI commands parser
 *****************************************************************************/

#pragma once

#include <unordered_map>
#include <string>

enum class CliCommandType
{
	Build,
	Run,
	CreateProject,
	Version,
	Unknown
};

struct CliCommandArgument
{
	CliCommandType type;
	std::string argument;
};

class CliCommand
{
public:
	CliCommand();
	~CliCommand();

	// Parsing the input commands to the program
	CliCommandArgument Parse(int argc, char* argv[]);

private:
};