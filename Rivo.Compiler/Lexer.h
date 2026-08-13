/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	Lexer.h
 * Date		Created: 16.06.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Lexer for rivox source files
 *****************************************************************************/

#pragma once

#include <vector>

#include "LexerTokens.h"
#include "Core/Debug.h"

class Lexer
{
public:
	Lexer();
	~Lexer();

	// Initialize 
	bool Initialzie(const std::string& fileContent);

	// Start of lexer
	void StartLexer();

	// Get all tokens
	std::vector<LexerToken> GetTokens();

protected:

	// Advance cursor
	char Advance();

	// Get char from string
	char PeekChar(int indexOffset = 0);

	// Detect and erase comments from string
	void EraseComments();

	// Detect and erase whitespace
	void EraseWhitespace();

	// Check single symbols
	void CheckSingleSymbols(char ch);

	// Check identifier
	bool CheckIdentifier(char ch);

	// Check numbers
	bool CheckNumber(char ch);

	// Check string
	bool CheckString(char ch);

	// Check boolean state
	bool CheckBoolean(std::string str);

	// Check brackets
	bool CheckBrackets(char ch);

	std::string ReadRawBlock();

	std::string ReadFunction();

	// Utils
	// Read string while condition is true
	std::string ReadWhile();

	// Add token to vector
	void AddToken(LexerTokenType tokenType, std::string tokenValue);

	// Is buffer is ended
	bool IsAtEnd();
	

private:
	std::string mSourceString;
	int mLine;
	int mCurrentColumn;
	int mCursorPosition;

	std::vector<LexerToken> mTokens;
};