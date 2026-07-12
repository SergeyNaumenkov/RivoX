/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	RivoxConfig.cpp
 * Date		Created: 11.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Parser for app config file
 *****************************************************************************/

#include "RivoxConfig.h"

#include "nlohmann/json/json.hpp"

RivoxConfig::RivoxConfig()
{

}

RivoxConfig::~RivoxConfig()
{

}

/// <summary>
/// Parse config
/// </summary>
/// <param name="configContent"></param>
/// <returns></returns>
RivoxConfigData RivoxConfig::Parse(const std::string& configContent)
{
	auto json = nlohmann::json::parse(configContent);
	RivoxConfigData data = {};

	if (json.contains("projectName"))
		data.projectName = json["projectName"].get<std::string>();

	if (json.contains("entry"))
		data.entryFile = json["entry"].get<std::string>();

	if (json.contains("outputDir"))
		data.outputDir = json["outputDir"].get<std::string>();

	return data;
}
