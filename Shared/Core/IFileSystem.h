/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	IFileSystem.h
 * Date		Created: 13.06.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Shared interface for all FileSystem implements
 *****************************************************************************/

#pragma once

#include <string>

class IFileSystem
{
public:

	virtual ~IFileSystem() = default;

	// Read file and get content
	virtual std::string ReadFile(const std::string& path) = 0;

	// Write content into file
	virtual bool WriteFile(const std::string& path, const std::string& content) = 0;

	// Check for exist file
	virtual bool IsFileExists(const std::string& path) = 0;

	// Create directory
	virtual bool CreateDirectory(std::string directoryName) = 0;

	// Check for exist directory
	virtual bool IsDirectoryExists(const std::string& path) = 0;

	// Get current directory
	virtual std::string GetCurrentDirectory() = 0;

};