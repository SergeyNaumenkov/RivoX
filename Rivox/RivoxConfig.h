/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	RivoxConfig.h
 * Date		Created: 11.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Parser for app config file
 *****************************************************************************/

#pragma once

#include <string>

struct RivoxConfigData
{
	std::string projectName;
	std::string entryFile;
	std::string outputDir;
};

class RivoxConfig
{
public:
	RivoxConfig();
	~RivoxConfig();

	// Parse config
	RivoxConfigData Parse(const std::string& configContent);

private:

};