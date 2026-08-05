/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	App.h
 * Date		Created: 02.08.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		App class for launch need task from Command Line Arguments
 *****************************************************************************/

#pragma once

#include "CommandLine.h"
#include "RivoxConfig.h"

class RivoXApp
{
public:
	RivoXApp();
	~RivoXApp();

	// Launch app 
	int launch(Command cmd);

private:
	bool ParseConfigFile();

	int RunBuild();
	int RunApplication();
	int CreateProject(std::string projectName);

	RivoxConfigData mProjectConfig;
};