/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	Rivox.Starter.cpp
 * Date		Created: 13.06.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Tester of project modules
 *****************************************************************************/

#include <iostream>
#include <windows.h>

#include "Core/Debug.h"
#include "Core/IFileSystem.h"
#include "Core/ServiceLocator.h"

#include "Compiler/ICompiler.h"

#include "Scaffold/IScaffold.h"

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

/// <summary>
/// Program entry point
/// </summary>
/// <param name="argc"></param>
/// <param name="argv"></param>
/// <returns></returns>
int main(int argc, char* argv[])
{
	auto entryFile = ParseEntryPointArguments(argc, argv);
	if (entryFile == "")
		entryFile = StartConstants::kDefaultPathOfEntryFile;

	// Load file system
	auto fs = LoadAndGetFileSystem();
	if (!fs)
		return 1;

	// Save FileSystem in ServiceLocator
	ServiceLocator::Instance()->Register(StartConstants::kFileSystemServiceName, fs);

/*	// Load scaffold
	auto scLib = LoadLibraryA("Rivox.Scaffold.dll");
	auto scEntryPoint = reinterpret_cast<IScaffold * (*)()>(GetProcAddress(scLib, "GetRivoxScaffold"))();
	scEntryPoint->CreateProject("TestApp");

	return 0;*/


	// Get compiler
	auto compiler = LoadAndGetCompilerSystem();
	if (!compiler)
		return 1;

	// Initialize compiler
	if (!compiler->Initialize())
	{
		Debug::PrintError("Compiler initialization failed!");
		return 1;
	}

	// Read entry point file
	auto rvxContent = fs->ReadFile(entryFile);
	if (rvxContent.empty())
	{
		Debug::PrintError("Entry file '{}' is empty or not found!", entryFile);
		return 1;
	}

	// Start compiler
	compiler->Compile(rvxContent);

	return 0;
}
