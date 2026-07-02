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

 // nlohmann/json
#include "nlohmann/json/json.hpp"
using json = nlohmann::ordered_json;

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
	json RecursiveViewNodeJson(ASTViewNode* viewNode);

	// Generate js scripts from script section in AST
	std::string GenerateScripts();

	RootNode* mAstRoot;
};