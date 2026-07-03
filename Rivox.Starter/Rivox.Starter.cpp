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

IFileSystem* LoadAndGetFileSystem()
{
	HMODULE dll = LoadLibraryA("Rivo.Core.dll");
	auto fs = (IFileSystem * (*)())GetProcAddress(dll, "CreateFileSystem");
	return fs();
}

ICompiler* LoadAndGetCompiler()
{
	HMODULE dll = LoadLibraryA("Rivo.Compiler.dll");
	auto compiler = (ICompiler * (*)())GetProcAddress(dll, "CreateCompiler");
	return compiler();
}

int main(int argc, char* argv[])
{
	std::string entryPointFile = "content\\index.rvx";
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
	Debug::PrintMessage("Entry point file: {}", entryPointFile);

	char cwd[MAX_PATH];
	GetCurrentDirectoryA(MAX_PATH, cwd);
	Debug::PrintMessage("Project path: {}", cwd);

	auto fs = LoadAndGetFileSystem();

	std::string fileSystemString = "FileSystem";
	ServiceLocator::Instance()->Register(fileSystemString, fs);

	// Get compiler
	auto compiler = LoadAndGetCompiler();
	if (!compiler->Initialize())
		return 1;

	auto rvxContent = fs->ReadFile(entryPointFile);
	compiler->Compile(rvxContent);


	return 0;
}
