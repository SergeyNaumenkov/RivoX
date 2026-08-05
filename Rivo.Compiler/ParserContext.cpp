/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	ParserContext.cpp
 * Date		Created: 06.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		A context for linking data between sections
 *****************************************************************************/

#include "ParserContext.h"
#include <Exceptions/ParserException.h>

std::string TokenTypeToString(LexerTokenType tokenType)
{
	switch (tokenType)
	{
	case LexerTokenType::None:
		return "None";
	case LexerTokenType::Identifier:
		return "Identifier";
	case LexerTokenType::Number:
		return "Number";
	case LexerTokenType::String:
		return "String";
	case LexerTokenType::Boolean:
		return "Boolean";
	case LexerTokenType::Section:
		return "Section";
	case LexerTokenType::LeftBrace:
		return "'{'";
	case LexerTokenType::RightBrace:
		return "'}'";
	case LexerTokenType::LeftParen:
		return "'('";
	case LexerTokenType::RightParen:
		return "')'";
	case LexerTokenType::LeftBracket:
		return "'['";
	case LexerTokenType::RightBracket:
		return "']'";
	case LexerTokenType::Equal:
		return "'='";
	case LexerTokenType::Dot:
		return "'.'";
	case LexerTokenType::Comma:
		return "','";
	case LexerTokenType::Colon:
		return "':'";
	case LexerTokenType::Semicolon:
		return "';'";
	case LexerTokenType::Hash:
		return "'#'";
	case LexerTokenType::RawBlock:
		return "RawBlock";
	case LexerTokenType::EndOfFile:
		return "EndOfFile";
	}

	return "Unknown";
}

ParserContext::ParserContext()
{
	mTokens = {};
	mCurrentIndex = 0;
}

ParserContext::ParserContext(std::vector<LexerToken> tokens)
{
	mTokens = tokens;
	mCurrentIndex = 0;
}

ParserContext::~ParserContext()
{
}

/// <summary>
/// Peek next token
/// </summary>
/// <returns>Token</returns>
LexerToken ParserContext::PeekToken()
{
	if (mCurrentIndex >= mTokens.size())
		return mTokens.back();

	return mTokens[mCurrentIndex];
}

bool ParserContext::Check(LexerTokenType type)
{
	return PeekToken().mTokenType == type;
}

/// <summary>
/// Go to next token 
/// </summary>
/// <returns></returns>
LexerToken ParserContext::Advance()
{
	if (mCurrentIndex >= mTokens.size())
		return mTokens[mTokens.size() - 1];

	return mTokens[mCurrentIndex++];
}

/// <summary>
/// Check current token
/// </summary>
/// <param name="expectedToken"></param>
/// <returns></returns>
LexerToken ParserContext::Consume(LexerTokenType expectedToken)
{
	if (!Check(expectedToken))
	{
		LexerToken current = PeekToken();
		extern std::string TokenToString(LexerTokenType type);

		throw ParserException(
			"Expected '" + TokenTypeToString(expectedToken) + "' but got '" + TokenTypeToString(current.mTokenType) + "' ('" + current.mToken + "')",
			current.mLine,
			current.mColumn
		);
	}

	return Advance();
}

int ParserContext::GetLine()
{
	LexerToken current = PeekToken();
	return current.mLine;
}

int ParserContext::GetColumn()
{
	LexerToken current = PeekToken();
	return current.mColumn;
}

/// <summary>
/// Get next token type
/// </summary>
/// <returns></returns>
LexerTokenType ParserContext::PredictType()
{
	return GetCurrentToken().mTokenType;
}

/// <summary>
/// Get current token
/// </summary>
/// <returns></returns>
LexerToken ParserContext::GetCurrentToken()
{
	return mTokens[mCurrentIndex];
}
