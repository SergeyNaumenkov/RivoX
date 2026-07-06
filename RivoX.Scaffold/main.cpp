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
#include <Core/ServiceLocator.h>
#include <Core/IFileSystem.h>

class RivoxScaffoldProject : public IScaffold
{
public:
	RivoxScaffoldProject();
	~RivoxScaffoldProject();

	// Create project 
	void CreateProject(std::string projectName) override;

private:

};

RivoxScaffoldProject::RivoxScaffoldProject()
{

}

RivoxScaffoldProject::~RivoxScaffoldProject()
{

}

std::string htmlTemplate = R"(
<!DOCTYPE html>
<html lang="en">
<head >
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>{{Title_Project_Name}}</title>

    <link rel="stylesheet" href="MainStyles.css">
</head>
<body>

    <div id="app">
    </div>
    
</body>
<script src="rivox.main.js"></script>
<script src="index.js"></script>
</html>
)";

/// <summary>
/// Create project 
/// </summary>
/// <param name="projectName"></param>
void RivoxScaffoldProject::CreateProject(std::string projectName)
{
	// Get file system
	std::string fileSystemString = "FileSystem";
	auto fs = ServiceLocator::Instance()->Get<IFileSystem>(fileSystemString);

	std::vector<std::string> subFolders{ "\\scripts\\", "\\styles\\", "\\components\\" };

	auto isCreated = fs->CreateDirectory(projectName);
	if (!isCreated)
	{
		return;
	}

	// Create subfolders
	for (auto& folderName : subFolders)
	{
		isCreated = fs->CreateDirectory(projectName + folderName);
		if (!isCreated)
		{
			return;
		}

		// Create file
		fs->WriteFile(projectName + folderName + "\\index.html", htmlTemplate);
	}
}

extern "C"
{
	__declspec(dllexport) IScaffold* GetRivoxScaffold()
	{
		return new RivoxScaffoldProject();
	}
}