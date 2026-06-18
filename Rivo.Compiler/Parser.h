/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	Parser.h
 * Date		Created: 18.06.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Parser for tokens from lexer and build AST Tree
 *****************************************************************************/

#pragma once

#include <vector>
#include <unordered_map>
#include "LexerTokens.h"

enum class AstStateNodeValueTypes
{
	String,
	Number,
	Array
};

struct AstStateNodeValues
{
	AstStateNodeValueTypes type;
	std::string value;
};

struct ASTStateNode
{
	std::unordered_map<std::string, AstStateNodeValues> values;
};

struct ASTScriptNode
{
	std::string scriptBody;
};

enum class ASTViewNodeType
{
	Element,
	String,
	Variable
};

struct ASTViewNode
{
	ASTViewNodeType nodeType;
	std::string tag;
	std::unordered_map<std::string, std::string> props;
	std::vector<ASTViewNode*> childrens;
};

struct RootNode
{
	ASTViewNode* mViewState = nullptr;
	ASTStateNode* mStateNode = nullptr;
	ASTScriptNode* mScriptNode = nullptr;
};

class Parser
{
public:
	Parser();
	~Parser();

	// Start 
	RootNode* Start(std::vector<LexerToken> tokens);

protected:

	// Get current token from vector
	LexerToken PeekToken();

	// Move token cursor 
	LexerToken Advance();

	LexerToken Consume(LexerTokenType expectedToken);

	// Check current token
	bool Check(LexerTokenType type);


	// main

	// Parse State Section
	ASTStateNode* ParseStateSection();

	// Parse View Section
	ASTViewNode* ParseViewSection();

	// Parse View childrens 
	ASTViewNode* ParseChildrens();

private:
	std::vector<LexerToken> mLexerTokens;
	int mCurrentIndex;
};