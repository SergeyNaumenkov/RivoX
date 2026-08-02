/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	CommandLine.h
 * Date		Created: 02.08.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Parsing and processing command-line arguments
 *****************************************************************************/

#pragma once

#include <vector>
#include <string>

enum class CommandType
{
	Build,
	Launch,
	NewProject,
	Unknown
};

struct Command
{
	CommandType type;
	std::vector <std::string> commandArgs;
};

class CommandLine
{
public:
	CommandLine();
	~CommandLine();

	// Parse input command line arguments
	Command Parse(int argc, char* argv[]);

private:

};