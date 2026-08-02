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

#include <iostream>

#include "ModuleLoader.h"

#include "Core/IFileSystem.h"
#include "Compiler/ICompiler.h"
#include "Core/ServiceLocator.h"

#include "CommandLine.h"
#include "App.h"

bool LoadAllModules()
{
	ModuleLoader moduleLoader = {};

	// Load File System
	using CreateFileSystemFn = IFileSystem * (*)();
	auto fs = moduleLoader.LoadModule<CreateFileSystemFn>("Rivo.Core.dll", "CreateFileSystem")();
	if (!fs)
		return false;

	// Load compiler
	using CreateCompilerFn = ICompiler * (*)();
	auto compiler = moduleLoader.LoadModule<CreateCompilerFn>("Rivo.Compiler.dll", "CreateCompiler")();
	if (!compiler)
		return false;

	ServiceLocator::Instance()->Register("FileSystem", fs);
	ServiceLocator::Instance()->Register("Compiler", compiler);

	return true;
}

void PrintDefaultInformation()
{
	auto fs = ServiceLocator::Instance()->Get<IFileSystem>("FileSystem");

	auto currentDirectory = fs->GetCurrentDirectory();
	const char* rivoXVersion = "0.0.1";


	// Print
	Debug::PrintMessage("===========================================");
	Debug::PrintMessage("RivoX Version: {}", rivoXVersion);
	Debug::PrintMessage("Current Directory: {}", currentDirectory);
	Debug::PrintMessage("===========================================");
}

int main(int argc, char* argv[])
{
	// Load and initialize all RivoX modules
	if (!LoadAllModules())
		return 1;

	// Print 
	PrintDefaultInformation();

	// Parse command line arguments
	CommandLine cmdline = {};
	auto cmd = cmdline.Parse(argc, argv);

	if (cmd.type == CommandType::Unknown)
	{
		Debug::PrintError("Failed launch RivoX app, because command line argument is unknown!");
		return 1;
	}

	RivoXApp app;
	return app.launch(cmd);
}

