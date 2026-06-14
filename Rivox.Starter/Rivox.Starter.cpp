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

IFileSystem* LoadAndGetFileSystem()
{
	HMODULE dll = LoadLibraryA("Rivo.Core.dll");
	auto fs = (IFileSystem * (*)())GetProcAddress(dll, "CreateFileSystem");
	return fs();
}

int main()
{
	char cwd[MAX_PATH];
	GetCurrentDirectoryA(MAX_PATH, cwd);
	Debug::PrintMessage("Project path: {}", cwd);

	auto fs = LoadAndGetFileSystem();
	auto content = fs->ReadFile("content\\index.html");

	fs->WriteFile("content\\index.html", "daoisnduabsfub 39ubfg9u423bqdaisnduasduias");

	if (fs->IsFileExists("content\\index.rvx"))
	{
		Debug::PrintMessage("File is found!");
	}

}
