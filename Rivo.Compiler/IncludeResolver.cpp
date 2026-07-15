/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	IncludeRevolcer.cpp
 * Date		Created: 02.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Resolver parsed includes
 *****************************************************************************/

#include "Core/IFileSystem.h"
#include "Core/ServiceLocator.h"
#include "IncludeResolver.h"

#include "Lexer.h"
#include "Parser.h"

IncludeResolver::IncludeResolver()
{

}

IncludeResolver::~IncludeResolver()
{

}

/// <summary>
/// Resolve AST Node with includes
/// </summary>
/// <param name="node">AST Includes Node</param>
void IncludeResolver::Resolve(ASTIncludesNode* node)
{
	for (auto& inc : node->includes)
	{
		switch (inc.type)
		{
		case ASTIncludeType::Component:
		{
			if (std::find(mComponentPaths.begin(), mComponentPaths.end(), inc.path) == mComponentPaths.end())
			{
				mComponentPaths.push_back(inc.path);
			}
			break;
		}
		case ASTIncludeType::StyleSheet:
		{
			if (std::find(mStylePaths.begin(), mStylePaths.end(), inc.path) == mStylePaths.end())
			{
				mStylePaths.push_back(inc.path);
			}
			break;
		}
		case ASTIncludeType::Script:
		{
			if (std::find(mJSPaths.begin(), mJSPaths.end(), inc.path) == mJSPaths.end())
			{
				mJSPaths.push_back(inc.path);
			}
			break;
		}
		default:
			break;
		}
	}
}

/// <summary>
/// Get merged CSS bundle
/// </summary>
/// <returns></returns>
std::string IncludeResolver::GetCSSBundle()
{
	return mCSSBundle;
}

/// <summary>
/// Get merged JS from includes
/// </summary>
/// <returns></returns>
std::string IncludeResolver::GetMergedJS()
{
	return mJSBundle;
}

/// <summary>
/// Get compiled components
/// </summary>
/// <returns></returns>
std::unordered_map<std::string, RootNode*> IncludeResolver::GetCompiledComponents()
{
	return mComponents;
}

/// <summary>
/// Merge all .css files in bundle
/// </summary>
void IncludeResolver::MergeStyleSheetFiles()
{
	const char* basePath = "content\\";

	// Get file system
	std::string fileSystemString = "FileSystem";
	auto fs = ServiceLocator::Instance()->Get<IFileSystem>(fileSystemString);

	for (auto& path : mStylePaths)
	{
		auto cssFileContent = fs->ReadFile(basePath + path);
		mCSSBundle += cssFileContent + '\n' + '\n';
	}
}

/// <summary>
/// Merge all .js files in bundle
/// </summary>
void IncludeResolver::MergeJavaScriptFiles()
{
	const char* basePath = "content\\";

	// Get file system
	std::string fileSystemString = "FileSystem";
	auto fs = ServiceLocator::Instance()->Get<IFileSystem>(fileSystemString);

	for (auto& path : mJSPaths)
	{
		auto jsFileContentMerged = fs->ReadFile(basePath + path);
		mJSBundle += jsFileContentMerged + '\n' + '\n';
	}
}

/// <summary>
/// Compile component include
/// </summary>
void IncludeResolver::CompileRVXComponent()
{
	const char* basePath = "content\\";

	// Get file system
	std::string fileSystemString = "FileSystem";
	auto fs = ServiceLocator::Instance()->Get<IFileSystem>(fileSystemString);

	for (auto& path : mComponentPaths)
	{
		std::string componentContent = fs->ReadFile("content\\" + path);

		// Start lexer
		Lexer lexer = {};
		auto res = lexer.Initialzie(componentContent);
		if (!res)
		{

			break;
		}

		lexer.StartLexer();
		 
		Parser parser = {};
		auto componentNode = parser.Start(lexer.GetTokens());

		auto f = path.find_last_of('\\');
		if(f == std::string::npos)
			f = path.find_last_of('/');
		auto s = path.find_last_of('.');

		size_t start = (f == std::string::npos) ? 0 : f + 1;

		auto componentName = path.substr(start, s - start);
		mComponents[componentName] = componentNode;
	}
}

/// <summary>
/// Write all resolved content
/// </summary>
void IncludeResolver::WriteStylesBundle()
{
	std::string basePath = "content\\";

	// Get file system
	std::string fileSystemString = "FileSystem";
	auto fs = ServiceLocator::Instance()->Get<IFileSystem>(fileSystemString);

	if (mCSSBundle != "")
	{
		auto outStringPath = basePath + "MainStyles.css";
		fs->WriteFile(outStringPath, mCSSBundle);
	}
}
