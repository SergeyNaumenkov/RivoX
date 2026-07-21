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

#include "JSCodeWriter.h"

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

	// Set JS bundle from includes
	void SetJavaScriptBundle(std::string bundle);

	// Set compiled AST from component includes
	void SetIncludeComponentNodes(std::unordered_map<std::string, RootNode*> nodes);

	// Generate
	std::string StartGenerator();

private:

	json ExpandComponents(ASTViewNode* comp);

	// Generate render function from view section in AST
	std::string GenerateRender();

	//json RecursiveViewNodeJson(ASTViewNode* viewNode);
	std::string RecursiveViewNodeJson(ASTViewNode* viewNode);

	// Generate components
	std::string GenerateComponents();
	ASTComponent* mCurrentComponent;

	// Generate js scripts from script section in AST
	std::string GenerateScripts();

	std::string mJavaScriptMergedBundle;
	std::unordered_map<std::string, RootNode*> mCompiledNodes;

	JSCodeWriter mJSCodeWriter;

	// props in components
	std::vector<ASTViewElementProp> mCurrentProps;

	RootNode* mAstRoot;
};