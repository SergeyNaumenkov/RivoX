/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	Rivox.cpp
 * Date		Created: 11.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Entry point for framework
 *****************************************************************************/

#include <windows.h>
#include <shellapi.h>
#pragma comment(lib, "shell32.lib") 

#include "Core/Debug.h"
#include "Core/StopWatch.h"
#include "CliCommand.h"

#include "Core/IFileSystem.h"
#include "Core/ServiceLocator.h"

#include "Compiler/ICompiler.h"

#include "Scaffold/IScaffold.h"

#include "RivoxConfig.h"

namespace StartConstants
{
	// name of core dll
	constexpr const char* kCoreDllName = "Rivo.Core.dll";
	constexpr const char* kCompilerDllName = "Rivo.Compiler.dll";
	constexpr const char* kFileSystemServiceName = "FileSystem";
	constexpr const char* kDefaultPathOfEntryFile = "content\\index.rvx";
}

/// <summary>
/// Load Core dll and get FileSystem implmements
/// </summary>
/// <returns>Pointer on the IFileSystem implements</returns>
static IFileSystem* LoadAndGetFileSystem()
{
	// Load dll
	auto dll = LoadLibraryA(StartConstants::kCoreDllName);
	if (!dll)
	{
		Debug::PrintError("Failed to load '{}'", StartConstants::kCoreDllName);
		return nullptr;
	}

	// Get function from virtual address table in dll
	auto createFileSystemFn = reinterpret_cast<IFileSystem * (*)()>(GetProcAddress(dll, "CreateFileSystem"));
	if (!createFileSystemFn)
	{
		Debug::PrintError("Failed to resolve 'CreateFileSsytem' in '{}'!", StartConstants::kCoreDllName);
		return nullptr;
	}

	return createFileSystemFn();
}

/// <summary>
/// Load Compiler dll and get Compiler implmements
/// </summary>
/// <returns>Pointer on the Compiler implements</returns>
static ICompiler* LoadAndGetCompilerSystem()
{
	auto dll = LoadLibraryA(StartConstants::kCompilerDllName);
	if (!dll)
	{
		Debug::PrintError("Failed to load '{}'", StartConstants::kCompilerDllName);
		return nullptr;
	}

	auto createCompilerSystemFn = reinterpret_cast<ICompiler * (*)()>(GetProcAddress(dll, "CreateCompiler"));
	if (!createCompilerSystemFn)
	{
		Debug::PrintError("Failed to resolve 'CreateFileSsytem' in '{}'!", StartConstants::kCompilerDllName);
		return nullptr;
	}

	return createCompilerSystemFn();
}

/// <summary>
/// Parse arguments and get entry point file is exist
/// </summary>
/// <param name="argc"></param>
/// <param name="argv"></param>
/// <returns></returns>
static std::string ParseEntryPointArguments(int argc, char* argv[])
{
	std::string entryPointFile = "";
	for (int i = 0; i < argc; i++)
	{
		std::string arg = argv[i];
		if (arg.substr(1) == "entry")
		{
			i++;
			arg = argv[i];
			entryPointFile = arg;
		}
	}

	return entryPointFile;
}

void RunBuild(std::string entryfile, IFileSystem*& fs)
{
	auto compiler = LoadAndGetCompilerSystem();
	if (!compiler)
		return;

	// Initialize compiler
	if (!compiler->Initialize())
	{
		Debug::PrintError("Compiler initialization failed!");
		return;
	}

	auto content = fs->ReadFile(entryfile);
	if (content.empty())
	{
		Debug::PrintError("File '{}' is not exist!", entryfile);
		return;
	}
	compiler->Compile(content);
}

void OpenPreviewAfterCompile(const std::string& cwd, const std::string& htmlFile)
{
	auto file = cwd + "\\" + htmlFile;
	ShellExecuteA(nullptr, "open", file.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
}

int main(int argc, char* argv[])
{
	auto fs = LoadAndGetFileSystem();
	if (!fs)
		return 1;

	auto curDir = fs->GetCurrentDirectory();
	Debug::PrintMessage("Current directory: {}", curDir);

	// Save FileSystem in ServiceLocator
	ServiceLocator::Instance()->Register(StartConstants::kFileSystemServiceName, fs);

	auto cmd = CliCommand().Parse(argc, argv);
	switch (cmd.type)
	{
	case CliCommandType::Build:
	{
		Debug::PrintMessage("Project start building...");

		StopWatch timer = {};
		timer.Start();

		// Load project config
		std::string fileConfig = "default.json";
		auto configFile = fs->IsFileExists(fileConfig);
		if (!configFile)
		{
			Debug::PrintError("Failed open project, because config file for this project is not exists!");
			return 1;
		}

		auto rvxConfig = RivoxConfig().Parse(fs->ReadFile(fileConfig));
		RunBuild(rvxConfig.entryFile, fs);

		timer.Stop();
		auto timeRes = timer.GetElapsedMs();
		Debug::PrintMessage("Elapsed time: {}ms", timeRes);

		Debug::PrintMessage("Project was build");
	}
	break;

	case CliCommandType::Run:
	{
		// Load project config
		std::string fileConfig = "default.json";
		auto configFile = fs->IsFileExists(fileConfig);
		if (!configFile)
		{
			Debug::PrintError("Failed open project, because config file for this project is not exists!");
			return 1;
		}

		Debug::PrintMessage("Project start building...");
		auto rvxConfig = RivoxConfig().Parse(fs->ReadFile(fileConfig));
		RunBuild(rvxConfig.entryFile, fs);
		Debug::PrintMessage("Project was build");

		// Open compiled site
		Debug::PrintMessage("Project starting...");
		OpenPreviewAfterCompile(curDir, rvxConfig.outputDir + "\\index.html");
	}
	break;

	case CliCommandType::CreateProject:
	{
		auto scLib = LoadLibraryA("Rivox.Scaffold.dll");
		if (!scLib)
			return 1;

		auto scEntryPoint = reinterpret_cast<IScaffold * (*)()>(GetProcAddress(scLib, "GetRivoxScaffold"))();
		auto projectName = cmd.argument;

		StopWatch timer = {};
		timer.Start();

		Debug::PrintMessage("Starting create project: '{}' in directory: {}", projectName, curDir);
		scEntryPoint->CreateProject(projectName);

		timer.Stop();
		auto timeRes = timer.GetElapsedMs();
		Debug::PrintMessage("Elapsed time: {}ms", timeRes);

		FreeLibrary(scLib);
	}
	break;
	case CliCommandType::Version:
		Debug::PrintMessage("0.1.0");
		break;
	}

	return 0;
}
