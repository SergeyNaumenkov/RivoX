/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	FileSystem.cpp
 * Date		Created: 14.06.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Base class for FileSystem
 *****************************************************************************/

#include <string>
#include <unordered_map>

#include "Core/Debug.h"

class ServiceLocator
{
public:

	static void Register(std::string& name, void* service)
	{
		if (!service)
		{
			Debug::PrintError("Failed add '{}' service because its nullptr!", name);
			return;
		}

		mServices[name] = service;
	}

	template<typename T>
	static T* Get(std::string& name)
	{
		if (name.size() == 0)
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

		return static_cast<T*>(mServices[name]);
	}

private:
	inline static std::unordered_map<std::string, void*> mServices;
};