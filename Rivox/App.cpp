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

#include "App.h"
#include "Core/ServiceLocator.h"

#include "Compiler/ICompiler.h"
#include "Core/IFileSystem.h"

#include "RivoxConfig.h"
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
	default:
		return 1;
		break;
	}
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
	std::string fileCfg = "default.json";
	auto isConfigExist = fs->IsFileExists(fileCfg);
	if (!isConfigExist)
	{
		Debug::PrintError("Failed load project file config!");
		return 1;
	}

	// Read config file
	RivoxConfig rvxCfg = {};
	auto rvxConfig = rvxCfg.Parse(fs->ReadFile(fileCfg));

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
	if (!fs->IsFileExists(rvxConfig.entryFile))
	{
		Debug::PrintError("Failed load project entry file '{}'!", rvxConfig.entryFile);
		return 1;
	}
	auto entryContent = fs->ReadFile(rvxConfig.entryFile);

	Debug::PrintMessage("Build start for project: {}", rvxConfig.projectName);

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
