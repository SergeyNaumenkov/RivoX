/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	IncludeRevolcer.h
 * Date		Created: 02.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Resolver parsed includes
 *****************************************************************************/

#pragma once

#include <unordered_map>
#include "ASTNodes.h"

class IncludeResolver
{
public:
	IncludeResolver();
	~IncludeResolver();

	// Resolve AST Node with includes
	void Resolve(ASTIncludesNode* node);

	// Merge all .css files in bundle
	void MergeStyleSheetFiles();

	// Merge all .js files in bundle
	void MergeJavaScriptFiles();

	// Compile component include
	void CompileRVXComponent();

	// Get merged CSS bundle
	std::string GetCSSBundle();

	// Get merged JS from includes
	std::string GetMergedJS();

	// Get compiled components
	std::unordered_map<std::string, RootNode*> GetCompiledComponents();

	// Write all resolved content
	void WriteStylesBundle();

private:

	std::vector<std::string> mComponentPaths;
	std::unordered_map<std::string,RootNode*> mComponents;

	std::vector<std::string> mStylePaths;
	std::vector<std::string> mJSPaths;

	std::string mCSSBundle;
	std::string mJSBundle;
};