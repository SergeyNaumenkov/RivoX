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

#include "FileSystemWin.h"
#include "IFileSystem.h"

// Export function for creating a FileSystem
extern "C"
{
	__declspec(dllexport) IFileSystem* CreateFileSystem()
	{
		// Now only Windows support
		return new FileSystemWin();
	}
}