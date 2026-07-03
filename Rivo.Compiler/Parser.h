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

#include "ASTNodes.h"
#include "LexerTokens.h"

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

	// Get current token
	LexerToken GetCurrentToken();

	// main

	// Parse Include Section
	ASTIncludesNode* ParseIncludeSection();

	// Parse View Section
	ASTViewNode* ParseViewSection();

	// Parse View childrens 
	ASTViewNode* ParseChildrens();

	// Parse if section
	ASTViewNode* ParseIfSection();

	// Parse for section
	ASTViewNode* ParseForSection();

private:
	std::vector<LexerToken> mLexerTokens;
	int mCurrentIndex;
};