/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	FileSystem.h
 * Date		Created: 15.06.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Shared interface for Rivo files compiler
 *****************************************************************************/

#pragma once

#include <string>

class ICompiler
{
public:

	// Initialize compiler
	virtual bool Initialize() = 0;

	// Compile source file
	// output javascript string
	virtual std::string Compile(std::string& fileContent) = 0;

};