/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	JsGenerator.h
 * Date		Created: 20.06.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		JavaScript code generator based on AST Nodes
 *****************************************************************************/

#pragma once

#include "Parser.h"

class JavaScriptGenerator
{
public:
	JavaScriptGenerator();
	~JavaScriptGenerator();

	// Initialize
	bool Initialize(RootNode* root);

	// Generate
	std::string StartGenerator();

private:
	// Generate variables from state section in AST
	std::string GenerateState();

	// Generate render function from view section in AST
	std::string GenerateRender();
	std::string RecursiveViewGenerate(ASTViewNode* viewNode, int depth = 1);

	// Generate js scripts from script section in AST
	std::string GenerateScripts();

	RootNode* mAstRoot;
};