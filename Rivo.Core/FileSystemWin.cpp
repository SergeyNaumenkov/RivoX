/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	FileSystemWin.cpp
 * Date		Created: 13.06.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Implements of IFileSystem interface
 *		for windows systems
 *****************************************************************************/

#include <Windows.h>
#include <filesystem>

#include "FileSystemWin.h"
#include "Debug.h"

/*
	Need to impl:
		1. CreateDirectory - Create folder on directory
		2. GetFilesInDirectory - Get all files in folder and subfolders
		
		utils:
		1. GetFileName - Get name of file
		2. GetFileExtension - Get extension of file

*/

// fallback wrapper
struct FileHandler
{
	HANDLE handle;

	FileHandler(HANDLE _handle)
	{
		handle = _handle;
	}

	~FileHandler()
	{
		if (handle != INVALID_HANDLE_VALUE)
		{
			CloseHandle(handle);
		}
	}
};

FileSystemWin::FileSystemWin()
{

}

FileSystemWin::~FileSystemWin()
{

}

/// <summary>
/// Read file and get content
/// </summary>
/// <param name="path">Path to file</param>
/// <returns>File Content</returns>
std::string FileSystemWin::ReadFile(const std::string& path)
{
	// Try to open file
	FileHandler file = CreateFileA(
		path.c_str(),
		GENERIC_READ,
		0,
		nullptr,
		OPEN_EXISTING,
		FILE_ATTRIBUTE_NORMAL,
		nullptr
	);

	if (file.handle == INVALID_HANDLE_VALUE)
	{
		Debug::PrintError("Failed open '{}' file!", path.c_str());
		return "";
	}

	// Try to read
	DWORD bytesRead;
	auto fileSize = GetFileSize(file.handle, nullptr);
	std::string buf(fileSize, '\0');
	auto res = ::ReadFile(file.handle, buf.data(), fileSize, &bytesRead, nullptr);
	if (!res)
	{
		Debug::PrintError("Failed read from '{}'! Win Error: {}", path, GetLastError());
		return "";
	}

	return buf;
}

/// <summary>
/// Write content into file
/// </summary>
/// <param name="path">Path to file</param>
/// <param name="content">Content for write into file</param>
bool FileSystemWin::WriteFile(const std::string& path, const std::string& content)
{
	// Try to open file
	FileHandler file = CreateFileA(
		path.c_str(),
		GENERIC_WRITE,
		0,
		nullptr,
		CREATE_ALWAYS,
		FILE_ATTRIBUTE_NORMAL,
		nullptr
	);

	if (file.handle == INVALID_HANDLE_VALUE)
	{
		Debug::PrintError("Failed open '{}' file!", path.c_str());
		return false;
	}

	// Try to write
	DWORD bytesWritten;
	auto res = ::WriteFile(file.handle, content.c_str(), content.size(), &bytesWritten, nullptr);
	if (!res)
	{
		Debug::PrintError("Failed write content into '{}'! Win Error: {}", path, GetLastError());
		return false;
	}

	return true;
}

/// <summary>
/// Check for exist file
/// </summary>
/// <param name="path">Path to file</param>
/// <returns>True if file is exist otherwise false</returns>
bool FileSystemWin::IsFileExists(const std::string& path)
{
	auto at = GetFileAttributesA(path.c_str());
	return at != INVALID_FILE_ATTRIBUTES;
}

/// <summary>
/// Create directory
/// </summary>
/// <param name="directoryName"></param>
/// <returns></returns>
bool FileSystemWin::CreateDirectory(std::string directoryName)
{
	auto isCreated = ::CreateDirectoryA(directoryName.c_str(), nullptr);
	if (!isCreated)
	{
		auto error = GetLastError();

		if (error == ERROR_ALREADY_EXISTS)
		{
			Debug::PrintWarning("Directory '{}' already exists!", directoryName);
			return true; 
		}

		Debug::PrintError("Failed to create directory '{}', error code: {}", directoryName, error);
		return false;
	}

	return true;
}

/// <summary>
/// Check for exist directory
/// </summary>
/// <param name="path"></param>
/// <returns></returns>
bool FileSystemWin::IsDirectoryExists(const std::string& path)
{
	std::error_code rc;
	return std::filesystem::exists(path,rc) && std::filesystem::is_directory(path,rc);
}

/// <summary>
/// Get current directory
/// </summary>
/// <returns>string of current directory path</returns>
std::string FileSystemWin::GetCurrentDirectory()
{
	char buffer[MAX_PATH];
	auto len = ::GetCurrentDirectoryA(MAX_PATH, buffer);
	if (len == 0)
	{
		Debug::PrintError("Failed get current directory!");
		return "";
	}

	return std::string(buffer, len);
}
