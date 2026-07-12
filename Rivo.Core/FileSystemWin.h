/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	FileSystemWin.h
 * Date		Created: 13.06.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Implements of IFileSystem interface
 *		for windows systems
 *****************************************************************************/

#pragma once

#include "IFileSystem.h"

class FileSystemWin : public IFileSystem
{
public:
	FileSystemWin();
	~FileSystemWin();

	// Read file and get content
	std::string ReadFile(const std::string& path) override;

	// Write content into file
	bool WriteFile(const std::string& path, const std::string& content) override;

	// Check for exist file
	bool IsFileExists(const std::string& path) override;

	// Create directory
	bool CreateDirectory(std::string directoryName) override;

	// Check for exist directory
	bool IsDirectoryExists(const std::string& path) override;

	// Get current directory
	std::string GetCurrentDirectory() override;

private:

};