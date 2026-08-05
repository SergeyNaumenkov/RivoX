/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	App.cpp
 * Date		Created: 02.08.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		App class for launch need task from Command Line Arguments
 *****************************************************************************/

#include <windows.h>
#include <filesystem>

#include "App.h"
#include "Core/ServiceLocator.h"

#include "Compiler/ICompiler.h"
#include "Core/IFileSystem.h"

#include "Core/StopWatch.h"

#include "Scaffold/IScaffold.h"

RivoXApp::RivoXApp()
{

}

RivoXApp::~RivoXApp()
{

}

/// <summary>
/// Launch app 
/// </summary>
/// <param name="cmd"></param>
/// <returns></returns>
int RivoXApp::launch(Command cmd)
{
	switch (cmd.type)
	{
	case CommandType::Build:
		return RunBuild();
	case CommandType::NewProject:
		return CreateProject(cmd.commandArgs[0]);

	case CommandType::Launch:
	{
		auto buildResult = RunBuild();
		if (buildResult != 0)
			return 1;

		return RunApplication();
	}
		
	default:
		return 1;
		break;
	}
}

bool RivoXApp::ParseConfigFile()
{
	// Get file system
	auto fs = ServiceLocator::Instance()->Get<IFileSystem>("FileSystem");
	if (!fs)
	{
		Debug::PrintError("Failed get instance of FileSystem!");
		return false;
	}

	RivoxConfig rvxCfg = {};

	std::string fileCfg = "default.json";
	auto isConfigExist = fs->IsFileExists(fileCfg);
	if (!isConfigExist)
	{
		Debug::PrintError("Failed load project file config!");
		return 1;
	}

	mProjectConfig = rvxCfg.Parse(fs->ReadFile(fileCfg));

	return true;
}

int RivoXApp::RunBuild()
{
	// Get file system
	auto fs = ServiceLocator::Instance()->Get<IFileSystem>("FileSystem");
	if (!fs)
	{
		Debug::PrintError("Failed get instance of FileSystem!");
		return 1;
	}

	// Try load project configuration file
	if (!ParseConfigFile())
		return 1;

	// Run Build
	
	// Get compiler
	auto compiler = ServiceLocator::Instance()->Get<ICompiler>("Compiler");
	if (!compiler)
	{
		Debug::PrintError("Failed get instance of compiler!");
		return 1;
	}

	// Initialize compiler 
	if (!compiler->Initialize())
	{
		Debug::PrintError("Failed initialize compiler!");
		return 1;
	}

	// Get entry point file 
	if (!fs->IsFileExists(mProjectConfig.entryFile))
	{
		Debug::PrintError("Failed load project entry file '{}'!", mProjectConfig.entryFile);
		return 1;
	}
	auto entryContent = fs->ReadFile(mProjectConfig.entryFile);

	Debug::PrintMessage("Build start for project: {}", mProjectConfig.projectName);

	// Launch compiler
	StopWatch timer = {};
	timer.Start();
	auto isSuc = compiler->Compile(entryContent);
	timer.Stop();

	if (!isSuc)
		Debug::PrintError("Failed compile!, Elapsed time: {}ms", timer.GetElapsedMs());
	else
	{
		Debug::PrintMessage("The compilation was successful, Elapsed time: {}ms", timer.GetElapsedMs());
	}

	return !isSuc;
}

int RivoXApp::RunApplication()
{
	Debug::PrintMessage("Running application...");

	std::filesystem::path indexRvxPath = mProjectConfig.entryFile;
	std::filesystem::path indexHtmlPath = indexRvxPath.parent_path() / "index.html";

	ShellExecuteA(nullptr, "open", indexHtmlPath.string().c_str(), nullptr, nullptr, SW_SHOWNORMAL);

	return 0;
}

int RivoXApp::CreateProject(std::string projectName)
{
	auto scLib = LoadLibraryA("Rivox.Scaffold.dll");
	if (!scLib)
	{
		Debug::PrintError("Failed load Rivox.Scaffold library!");
		return 1;
	}

	auto scEntryPoint = reinterpret_cast<IScaffold * (*)()>(GetProcAddress(scLib, "GetRivoxScaffold"))();

	StopWatch timer = {};
	timer.Start();

	Debug::PrintMessage("Starting create project: '{}'", projectName);
	scEntryPoint->CreateProject(projectName);

	timer.Stop();
	auto timeRes = timer.GetElapsedMs();
	Debug::PrintMessage("Elapsed time: {}ms", timeRes);
	Debug::PrintMessage("Navigate to the project directory using 'cd {}' and run the 'rivox build' command", projectName);

	FreeLibrary(scLib);

	return 0;
}
