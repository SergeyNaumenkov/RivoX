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
#include <fstream>
#include <filesystem>

#include "IScaffold.h"
#include "Core/ServiceLocator.h"
#include "Core/IFileSystem.h"

#include "ProjectWritter.h"

 // json
#include "nlohmann/json/json.hpp"
using json = nlohmann::ordered_json;

class RivoxScaffoldProject : public IScaffold
{
public:
	RivoxScaffoldProject();
	~RivoxScaffoldProject();

	// Create project 
	ScaffoldReturnData CreateProject(std::string projectName) override;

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
ScaffoldReturnData RivoxScaffoldProject::CreateProject(std::string projectName)
{
	// Get file system
	std::string fileSystemString = "FileSystem";
	auto fs = ServiceLocator::Instance()->Get<IFileSystem>(fileSystemString);
	auto curDir = fs->GetCurrentDirectory();

	if (fs->IsDirectoryExists(projectName))
	{
		return ScaffoldReturnData{
			.mResult = false,
			.mErrorMessage = std::format("Failed create project '{}' because a project with that name already exists.", projectName)
		};
	}


	// Get path to exe
	char exeBuffer[MAX_PATH];
	GetModuleFileNameA(nullptr, exeBuffer, MAX_PATH);

	std::filesystem::path exePath = exeBuffer;
	exePath = exePath.parent_path();


	// Create project folder
	std::filesystem::path projectFolderName = curDir;
	std::filesystem::path projectPath = projectFolderName / projectName / "content";
	std::filesystem::create_directories(projectPath);

	// Generate config file
	json configJson;
	configJson["projectName"] = projectName;
	configJson["entry"] = "content/index.rvx";

	// convert to string
	std::string jsonString = configJson.dump(4);

	std::filesystem::path cfgFilePath = projectFolderName / projectName / "default.json";
	std::fstream cfgFileStream(cfgFilePath, std::ios::out);
	if (!cfgFileStream.is_open())
		return {};
	cfgFileStream << jsonString;
	cfgFileStream.close();

	// copy template content
	exePath = exePath / "template";
	std::filesystem::path copyTo = projectPath;
	std::filesystem::copy(exePath, copyTo, std::filesystem::copy_options::recursive);

	// Change title in index.html
	auto indexHtml = copyTo / "index.html";
	std::ifstream htmlIndex(indexHtml);

	// Read file 
	std::stringstream buffer;
	buffer << htmlIndex.rdbuf();
	std::string content = buffer.str();
	htmlIndex.close();

	std::string findText = "{RivoXApplication_ProjectName}";
	size_t pos = content.find(findText);
	if (pos == std::string::npos)
		return {};

	content.replace(pos, findText.length(), projectName);

	std::ofstream out(indexHtml, std::ios::trunc);
	out << content;
	out.close();

	Debug::PrintMessage("Project '{}' was created! Type 'rivox run' for build and run project", projectName);

	return {};
}

extern "C"
{
	__declspec(dllexport) IScaffold* GetRivoxScaffold()
	{
		return new RivoxScaffoldProject();
	}
}