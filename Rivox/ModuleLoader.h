/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	ModuleLoader.h
 * Date		Created: 30.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Module(dynamic library) for entry point application
 *****************************************************************************/

#pragma once

#include <Windows.h>
#include <vector>

#include "Core/Debug.h"

class ModuleLoader
{
public:
	ModuleLoader();
	~ModuleLoader();

	// Load module and get pointer on vtable
	template<typename T>
	T LoadModule(const char* moduleName, const char* funcName)
	{
		auto module = LoadLibraryA(moduleName);
		if (!module)
		{
			Debug::PrintError("Failed load '{}'!", moduleName);
			return nullptr;
		}

		return reinterpret_cast<T>(GetProcAddress(module, funcName));
	}

private:
	std::vector<void*> mModuleHandlers;
};