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

#include "LexerTokens.h"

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

// Script Node
// Done from @script section
struct ASTScriptNode
{
	std::string scriptBody;
};

// Node for one include
struct ASTIncludeNode
{
	std::string includeAlias;
	ASTIncludeType type;
	std::string path;
};

// Include Node
// Done from @includes section
struct ASTIncludesNode
{
	std::vector<ASTIncludeNode> includes;
};

// new code
enum class ASTExpressionType
{
	String,
	Number,
	Boolean,
	Identifier,
	MemberAccess,
	Array,
	Object,
	BinaryExpression
};

struct ASTExpression
{
	ASTExpressionType type;

	std::string value;
	std::vector<ASTExpression> arrayElements; // For array items

	ASTExpression* object; // Member access ( props )
	std::string property; // Member access ( right expr )

	// for object value
	std::vector<std::pair<std::string, ASTExpression>> objectEntries;

	// for binary expression (a === b, a == b, ...)
	ASTExpression* left = nullptr;
	ASTExpression* right = nullptr;
	LexerTokenType binaryOp;
};

struct ASTRefVariable
{
	std::string variableName;
	bool isReactivity = false;
	ASTExpression variableContent;
};

struct ASTStaticVariable
{
	std::string variableName;
	ASTExpression variableContent;
};

struct ASTPropDeclaration
{
	std::string name;
	ASTExpression defaultValue;
};

struct ASTViewElementProp
{
	std::string key;
	ASTExpression value;
	bool isSpread = false;
};

// View Node
// Done from @View section
struct ASTViewNode
{
	ASTViewNodeType nodeType;
	virtual ~ASTViewNode() = default;
};

struct ASTViewElementNode : public ASTViewNode
{
	std::string tag;
	std::vector<ASTViewElementProp> props;
	std::vector<ASTViewNode*> children;
};

struct ASTViewIfNode : public ASTViewNode
{
	ASTExpression condition;

	// child node of If block
	std::vector<ASTViewNode*> children;
	std::vector<ASTViewNode*> elseChildren;
};

struct ASTViewForNode : public ASTViewNode
{
	std::string item;
	ASTExpression list;

	// child node of for block
	std::vector<ASTViewNode*> children;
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

	std::unordered_map<std::string, ASTExpression> mProps;
};

struct ASTComponentStaticVar
{
	ASTExpression expression;
	bool isExported = false;
};

struct ASTComponentScope
{
	std::unordered_map<std::string, ASTComponentStaticVar> mStaticVars;
};

struct ASTComponent
{
	std::string mComponentName;

	ASTComponentProps* mProps = nullptr;
	ASTScriptNode* mScriptNode = nullptr;
	ASTViewNode* mViewState = nullptr;

	ASTComponentScope mScope;
};

struct LocalVariableScope
{
	std::unordered_map<std::string, ASTRefVariable> refVariables;
	std::unordered_map<std::string, ASTStaticVariable> staticVariables;
};

// Main Root Node
// For storage another nodes
struct RootNode
{
	ASTIncludesNode* mIncludeNode = nullptr;
	ASTViewNode* mViewState = nullptr;
	ASTScriptNode* mScriptNode = nullptr;

	LocalVariableScope* mLocalScopeVariables = nullptr;

	// component system
	ASTComponent* mComponentNode = nullptr;
};