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
	Identifier,
	Component,
	String,
	Variable,
	Binding,
	If,
	For
};

// View element prop types
enum class ASTViewElementPropType
{
	String,
	Identifier,
	Boolean,
	Number,
	Array
};

enum class ASTViewElementTagType
{
	String,
	Identifier,
	Boolean,
	Number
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

struct ASTViewElementProp
{
	ASTViewElementPropType type;
	std::string key;
	std::string value;

	std::vector<ASTViewElementProp> arrayElements;
};

struct MainViewNode
{

};

// View Node
// Done from @View section
struct ASTViewNode : public MainViewNode
{
	ASTViewNodeType nodeType;
	std::string tag;
	ASTViewElementTagType tagType;

	//std::unordered_map<std::string, std::string> props;
	std::vector<ASTViewElementProp> props;
	std::vector<ASTViewNode*> childrens;

	//  For if block
	std::string condition;

	// For for block
	std::string item;
	std::string list;
};

struct ASTComponentProp
{
	enum class PropType
	{
		String,
		Identifier,
		Array,
		Number
	};

	// prop type
	PropType type;

	// props: key and value
	// Only for flat value
	std::string propValue;

	// prop value for array, object
	std::vector<ASTComponentProp> arrayElement;
};

struct ASTComponentProps
{
	// Custom name for section, default (if user is not def new name = "_props_")
	std::string mAliasName = "props";

	std::unordered_map<std::string, ASTComponentProp> mProps;
};

struct ASTComponentConstants
{
	// key(name) and value
	std::unordered_map<std::string, std::string> mConstants;
};

struct ASTComponent
{
	std::string mComponentName;

	ASTComponentProps* mProps = nullptr;
	ASTComponentConstants* mConstants = nullptr;
	ASTScriptNode* mScriptNode = nullptr;
	ASTViewNode* mViewState = nullptr;
};

// Main Root Node
// For storage another nodes
struct RootNode
{
	ASTIncludesNode* mIncludeNode = nullptr;
	ASTViewNode* mViewState = nullptr;
	ASTScriptNode* mScriptNode = nullptr;

	// component system
	ASTComponent* mComponentNode = nullptr;
};