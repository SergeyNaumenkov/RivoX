/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	ProjectWritter.h
 * Date		Created: 12.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		class for writting files for new project
 *****************************************************************************/

#pragma once

#include <string>
#include <filesystem>
#include "Core/IFileSystem.h"

class ProjectWritter
{
public:
	ProjectWritter();
	~ProjectWritter();

	// Initialize
	bool Initialize(const std::string& projectName);

	// Prepare paths for new project
	bool CreateAllPaths();

	// Write config file
	bool WriteConfigFile();

	// Write rivox library ( js )
	// For test platform put it here
	// but later - remove from here 
	// and goes to compiler. when build is star - re-write library on the project
	bool WriteRVXLib();

	// Write html template
	bool WriteHTMLTemplate();

	// Write rivox template
	bool WriteRVXTemplate();

private:
	std::string mProjectName;
	IFileSystem* mFileSystem;

	std::filesystem::path mRootProjectFolder;
	std::filesystem::path mProjectContentFolder;
};