/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	LexerTokens.h
 * Date		Created: 16.06.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Structs for lexer
 *****************************************************************************/
#pragma once

#include <string>

enum class LexerTokenType
{
	None, // none
	Identifier,
	Number, // 1 2 3 4 5
	String, // "blah blah"
	Boolean, // True or False
	Section, // @state, @markup etc
	LeftBrace, // {
	RightBrace, // }
	LeftParen, // (
	RightParen, // )
	LeftBracket, // [
	RightBracket, // ]
	Equal, // =
	Dot, // .
	Comma, // ,
	Colon, // :
	Semicolon, // ;
	Hash, // #
	RawBlock, // in script section

	EndOfFile
};

struct LexerToken
{
	LexerToken(LexerTokenType type, std::string& tokenValue)
	{
		mTokenType = type;
		mToken = tokenValue;
	}

	LexerToken()
	{
		mTokenType = LexerTokenType::None;
		mToken = "";
	}

	LexerTokenType mTokenType;
	std::string mToken;
};