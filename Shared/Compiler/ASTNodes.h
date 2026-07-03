/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	ASTNodes.h
 * Date		Created: 02.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Nodes for all AST
 *****************************************************************************/

#pragma once

#include <unordered_map>
#include <string>
#include <vector>

/*
	TYPES
*/

// Include Node Types
enum class ASTIncludeType
{
	Component,
	StyleSheet,
	Script,
	Unknown
};

// View Node Types
enum class ASTViewNodeType
{
	Element,
	String,
	Variable,
	Binding,
	If,
	For
};

// Script Node
// Done from @script section
struct ASTScriptNode
{
	std::string scriptBody;
};

// Node for one include
struct ASTIncludeNode
{
	ASTIncludeType type;
	std::string path;
};

// Include Node
// Done from @includes section
struct ASTIncludesNode
{
	std::vector<ASTIncludeNode> includes;
};

// View Node
// Done from @View section
struct ASTViewNode
{
	ASTViewNodeType nodeType;
	std::string tag;
	std::unordered_map<std::string, std::string> props;
	std::vector<ASTViewNode*> childrens;

	//  For if block
	std::string condition;

	// For for block
	std::string item;
	std::string list;
};

// Main Root Node
// For storage another nodes
struct RootNode
{
	ASTIncludesNode* mIncludeNode = nullptr;
	ASTViewNode* mViewState = nullptr;
	ASTScriptNode* mScriptNode = nullptr;
};