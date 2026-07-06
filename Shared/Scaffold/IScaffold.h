/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	IScaffold.h
 * Date		Created: 05.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Interface for scaffold 
 *****************************************************************************/

#pragma once

#include <string>

class IScaffold
{
public:
	// Create project 
	virtual void CreateProject(std::string projectName) = 0;

};