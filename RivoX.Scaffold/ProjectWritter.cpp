/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	ProjectWritter.cpp
 * Date		Created: 12.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		class for writting files for new project
 *****************************************************************************/

#include "Core/ServiceLocator.h"
#include "Core/Debug.h"

#include "ProjectWritter.h"
#include "templates.h"

 // json
#include "nlohmann/json/json.hpp"
using json = nlohmann::ordered_json;

ProjectWritter::ProjectWritter()
{
	mFileSystem = nullptr;
}

ProjectWritter::~ProjectWritter()
{
}

/// <summary>
/// Initialize
/// </summary>
/// <param name="projectName"></param>
bool ProjectWritter::Initialize(const std::string& projectName)
{
	// Try get file system
	std::string fileSystemString = "FileSystem";
	mFileSystem = ServiceLocator::Instance()->Get<IFileSystem>(fileSystemString);
	if (!mFileSystem)
	{
		Debug::PrintError("[Scaffold]: Failed load FileSystem Instance!");
		return false;
	}

	mProjectName = projectName;

	mRootProjectFolder = mProjectName;
	mProjectContentFolder = mRootProjectFolder / "content";

	return true;
}

/// <summary>
/// Prepare paths for new project
/// </summary>
/// <returns></returns>
bool ProjectWritter::CreateAllPaths()
{
	// Create folder as project name
	auto isCreated = mFileSystem->CreateDirectory(mRootProjectFolder.string());
	if (!isCreated)
	{
		Debug::PrintError("Failed create root folder for project '{}'!", mProjectName);
		return false;
	}

	// Create 'content' folder in project folder
	isCreated = mFileSystem->CreateDirectory(mProjectContentFolder.string());
	if (!isCreated)
	{
		Debug::PrintError("Failed create content folder for project '{}'!", mProjectName);
		return false;
	}

	return true;
}

/// <summary>
/// Write config file
/// </summary>
/// <returns></returns>
bool ProjectWritter::WriteConfigFile()
{
	json configJson;
	configJson["projectName"] = mProjectName;
	configJson["entry"] = "content/index.rvx";
	configJson["outputDir"] = "content";

	// convert to string
	std::string jsonString = configJson.dump(4);

	auto path = mRootProjectFolder / "default.json";
	auto res = mFileSystem->WriteFile(path.string(), jsonString);

	return res;
}

/// <summary>
/// Write rivox library ( js )
/// </summary>
/// <returns></returns>
bool ProjectWritter::WriteRVXLib()
{
	auto path = mProjectContentFolder / "rivox.main.js";
	auto res = mFileSystem->WriteFile(path.string(), Rivox::ScaffoldTemplates::rivoxCoreJSTemplate);

	return res;
}

/// <summary>
/// Write html template
/// </summary>
/// <returns></returns>
bool ProjectWritter::WriteHTMLTemplate()
{
	auto path = mProjectContentFolder / "index.html";
	auto res = mFileSystem->WriteFile(path.string(), Rivox::ScaffoldTemplates::htmlTemplate);

	return res;
}

/// <summary>
/// Write rivox template
/// </summary>
/// <returns></returns>
bool ProjectWritter::WriteRVXTemplate()
{
	auto path = mProjectContentFolder / "index.rvx";
	auto res = mFileSystem->WriteFile(path.string(), Rivox::ScaffoldTemplates::rivoxSourceCodeTemplate);

	return res;
}
