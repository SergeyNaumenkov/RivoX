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

// blocks
#include "ControlFlowGenerator.h"
#include "ComponentGenerator.h"
#include "ElementGenerator.h"

// Context
#include "GeneratorContext.h"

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

	// Generate render function from view section in AST
	std::string GenerateRender();

	//json RecursiveViewNodeJson(ASTViewNode* viewNode);
	std::string RecursiveParseViewNode(ASTViewNode* viewNode, GeneratorContext ctx = {nullptr, nullptr});

	// Generate components
	std::string GenerateComponents();

	// Generate js scripts from script section in AST
	std::string GenerateScripts();

	std::string mJavaScriptMergedBundle;
	std::unordered_map<std::string, RootNode*> mCompiledNodes;

	RootNode* mAstRoot;

	// Generators

	ControlFlowGenerator mControlFlowGenerator;
	ComponentGenerator mComponentGenerator;
	ElementGenerator mElementGenerator;
};