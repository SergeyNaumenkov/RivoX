/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	main.cpp
 * Date		Created: 05.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Creating, editing templates for dynamic create projects from CLI
 *****************************************************************************/

#include <vector>

#include "IScaffold.h"
#include "Core/ServiceLocator.h"
#include "Core/IFileSystem.h"

#include "ProjectWritter.h"

class RivoxScaffoldProject : public IScaffold
{
public:
	RivoxScaffoldProject();
	~RivoxScaffoldProject();

	// Create project 
	void CreateProject(std::string projectName) override;

private:
	ProjectWritter mProjectWritter;
};

RivoxScaffoldProject::RivoxScaffoldProject()
{

}

RivoxScaffoldProject::~RivoxScaffoldProject()
{

}

/// <summary>
/// Create project 
/// </summary>
/// <param name="projectName"></param>
void RivoxScaffoldProject::CreateProject(std::string projectName)
{
	// Get file system
	std::string fileSystemString = "FileSystem";
	auto fs = ServiceLocator::Instance()->Get<IFileSystem>(fileSystemString);
	auto curDir = fs->GetCurrentDirectory();

	if (fs->IsDirectoryExists(projectName))
	{
		Debug::PrintError("Failed create project '{}' because a project with that name already exists.", projectName);
		return;
	}

	if (!mProjectWritter.Initialize(projectName))
		return;

	if (!mProjectWritter.CreateAllPaths())
		return;

	// Write config
	if (!mProjectWritter.WriteConfigFile())
		return;

	// Write rivox lib
	if (!mProjectWritter.WriteRVXLib())
		return;

	// Write html template
	if (!mProjectWritter.WriteHTMLTemplate())
		return;

	// Write rivox template
	if (!mProjectWritter.WriteRVXTemplate())
		return;

	Debug::PrintMessage("Project '{}' was created! Type 'rivox run' for build and run project", projectName);
}

extern "C"
{
	__declspec(dllexport) IScaffold* GetRivoxScaffold()
	{
		return new RivoxScaffoldProject();
	}
}