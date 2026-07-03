/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	ServiceLocator.h
 * Date		Created: 14.06.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Service locator
 *****************************************************************************/

#include <Windows.h>

#include <string>
#include <unordered_map>

#include "Core/Debug.h"

#define ExportFromDll __declspec(dllexport)

#define SaveDllClass(_class,_functionName) \
extern "C" { ExportFromDll void* _functionName(){static _class cl; return &cl;}}

template<class T> ExportFromDll T GetClassFromDll(const char* dll, const char* classFuncName)
{
	auto lib = GetModuleHandleA(dll);
	if (!lib) { lib = LoadLibraryA(dll); 
    if (!lib) 
        return nullptr; /*g_loadedDlls.push_back(lib);*/ }
	auto proc = GetProcAddress(lib, classFuncName);
	return proc ? (T)proc() : nullptr;
}

#define RIVOX_CORE_DLL "Rivo.Core.dll"
class ServiceLocator
{
public:
    static ServiceLocator* Instance()
    {
        static ServiceLocator* cached = nullptr; 
        if (!cached)
        {
            cached = GetClassFromDll<ServiceLocator*>(RIVOX_CORE_DLL, "GetServiceLocatorInstance");
        }
        return cached;
    }

    void Register(const std::string& name, void* service)
    {
        if (!service)
        {
            Debug::PrintError("Failed add '{}' service because its nullptr!", name);
            return;
        }
        mServices[name] = service;
    }

    template<typename T>
    T* Get(const std::string& name)
    {
        if (name.empty())
        {
            Debug::PrintWarning("Failed get '{}' service because service name is zero string!", name);
            return nullptr;
        }

        auto it = mServices.find(name);
        if (it == mServices.end())
        {
            Debug::PrintError("Service '{}' is not found!", name);
            return nullptr;
        }

        return static_cast<T*>(it->second);
    }

private:
    std::unordered_map<std::string, void*> mServices;
};