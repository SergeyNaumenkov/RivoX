/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	ParserContext.h
 * Date		Created: 06.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		A context for linking data between sections
 *****************************************************************************/

#pragma once

#include <vector>
#include "LexerTokens.h"

class ParserContext
{
public:
	ParserContext();
	ParserContext(std::vector<LexerToken> tokens);
	~ParserContext();

	/// <summary>
	/// Peek next token
	/// </summary>
	/// <returns>Token</returns>
	LexerToken PeekToken();

	// Check token
	bool Check(LexerTokenType type);

	// Go to next token 
	LexerToken Advance();

	// Check current token
	LexerToken Consume(LexerTokenType expectedToken);

	int GetLine();
	int GetColumn();

	// Get next token type
	LexerTokenType PredictType();

	// Get current token
	LexerToken GetCurrentToken();

private:
	std::vector<LexerToken> mTokens;
	size_t mCurrentIndex;
};