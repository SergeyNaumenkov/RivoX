/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	Lexer.cpp
 * Date		Created: 16.06.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Lexer for rivox source files
 *****************************************************************************/

#include <cctype>
#include "Lexer.h"

std::string TokenToString(LexerTokenType type)
{
	switch (type)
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
		return "Section";;
	case LexerTokenType::LeftBrace:
		return "LeftBrace";
	case LexerTokenType::RightBrace:
		return "RightBrace";
	case LexerTokenType::LeftParen:
		return "LeftParen";
	case LexerTokenType::RightParen:
		return "RightParen";
	case LexerTokenType::LeftBracket:
		return "LeftBracket";
	case LexerTokenType::RightBracket:
		return "RightBracket";
	case LexerTokenType::Equal:
		return "Equal";
	case LexerTokenType::Comma:
		return "Comma";
	case LexerTokenType::Semicolon:
		return "Semicolon";
	case LexerTokenType::RawBlock:
		return "RawBlock";
	case LexerTokenType::Colon:
		return "Colon";
	case LexerTokenType::Dot:
		return "Dot";
	case LexerTokenType::Spread:
		return "Spread";
	default:
		return "None";
		break;
	}
}

// Debug
void PrintAllTokens(std::vector<LexerToken> tokens)
{
	int line = 0;
	for (auto& token : tokens)
	{
		Debug::PrintMessage("{}. Token: {} -> Value: {}", line, TokenToString(token.mTokenType), token.mToken);
		line++;
	}
}

Lexer::Lexer()
{
	mSourceString = "";
	mLine = 1;
	mCursorPosition = 0;
}

Lexer::~Lexer()
{
}

/// <summary>
/// Initialize 
/// </summary>
/// <param name="fileContent">String with contents of source file</param>
/// <returns>if all intialized return true otherwise false</returns>
bool Lexer::Initialzie(const std::string& fileContent)
{
	if (fileContent.size() == 0)
	{
		Debug::PrintMessage("[Lexer]: String with file content is empty!");
		return false;
	}

	mSourceString = fileContent;

	return true;
}

std::string Lexer::ReadFunction()
{
	std::string result;

	// Read function name
	result += ReadWhile();

	// Read everything until function body ends
	int braceDepth = 0;
	bool bodyStarted = false;

	while (mCursorPosition < mSourceString.size())
	{
		char ch = PeekChar();

		if (ch == '{')
		{
			braceDepth++;
			bodyStarted = true;
		}
		else if (ch == '}')
		{
			braceDepth--;

			result += Advance();

			if (bodyStarted && braceDepth == 0)
				break;

			continue;
		}

		result += Advance();
	}

	return result;
}

/// <summary>
/// Start of lexer
/// </summary>
/// <returns>Vector with tokens</returns>
void Lexer::StartLexer()
{
	while (mCursorPosition < mSourceString.size())
	{
		// Remove whitespace
		EraseWhitespace();

		// Remove comment string
		EraseComments();

		EraseWhitespace();

		// Get char
		auto ch = PeekChar();

		// Start parse section
		if (ch == '@')
		{
			// Eat @
			Advance();

			// Get token section name
			std::string TokenName = ReadWhile();
			AddToken(LexerTokenType::Section, TokenName);

			if (TokenName == "script")
			{
				EraseWhitespace();
				EraseComments();
				EraseWhitespace();

				if (PeekChar() == '{')
				{
					Advance(); // Eat {
					std::string scriptBody = ReadRawBlock();
					Advance(); // Eat }
					AddToken(LexerTokenType::RawBlock, scriptBody);
				}
			}

			continue;
		}

		// Identifier
		if (CheckIdentifier(ch))
			continue;

		// Numbers
		if (CheckNumber(ch))
			continue;

		// String
		if (CheckString(ch))
			continue;

		// Brackets []
		if (CheckBrackets(ch))
			continue;

		// Check single symbols
		CheckSingleSymbols(ch);
	}

	//PrintAllTokens(mTokens);

	AddToken(LexerTokenType::EndOfFile, "EOF");
}

/// <summary>
/// Get all tokens
/// </summary>
/// <returns></returns>
std::vector<LexerToken> Lexer::GetTokens()
{
	return mTokens;
}

/// <summary>
/// Increase cursor
/// </summary>
/// <returns>Char under cursor</returns>
char Lexer::Advance()
{
	if (mCursorPosition >= mSourceString.size())
		return '\0';

	char ch = mSourceString[mCursorPosition++];

	if (ch == '\n')
	{
		mLine++;
		mCurrentColumn = 1;
	}
	else
	{
		mCurrentColumn++;
	}

	return ch;
}

/// <summary>
/// Get char from string
/// </summary>
/// <returns>return new char</returns>
char Lexer::PeekChar(int indexOffset)
{
	if (mCursorPosition >= mSourceString.size())
		return '\0';

	return mSourceString[mCursorPosition + indexOffset];
}

/// <summary>
/// Detect and erase comments from string
/// </summary>
void Lexer::EraseComments()
{
	// Single line comment
	if (PeekChar() == '/' && PeekChar(1) == '/')
	{
		Advance(); // /
		Advance(); // /

		while (PeekChar() != '\n')
		{
			Advance();
		}

		return;
	}

	// Multiline comment
	if (PeekChar() == '/' && PeekChar(1) == '*')
	{
		Advance(); // /
		Advance(); // *

		while (!(PeekChar() == '*' && PeekChar(1) == '/'))
		{
			Advance();
		}

		Advance(); // *
		Advance(); // /
	}
}

/// <summary>
///  Detect and erase whitespace
/// </summary>
void Lexer::EraseWhitespace()
{
	while (mCursorPosition < mSourceString.size())
	{
		char ch = PeekChar();
		if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n')
			Advance();
		else
			break;
	}
}

/// <summary>
/// Read string while condition is true
/// </summary>
/// <param name="c"></param>
/// <returns>String</returns>
std::string Lexer::ReadWhile()
{
	std::string result;

	while (mCursorPosition < mSourceString.size() &&
		(std::isalnum(PeekChar()) || PeekChar() == '_'))
	{
		result += Advance();
	}

	return result;
}

/// <summary>
/// Add token to vector
/// </summary>
/// <param name="tokenType">Type of token</param>
/// <param name="tokenValue">Value of token</param>
void Lexer::AddToken(LexerTokenType tokenType, std::string tokenValue)
{
	mTokens.push_back(LexerToken(tokenType, tokenValue, mLine, mCurrentColumn));
}

/// <summary>
/// Is buffer is ended
/// </summary>
/// <returns></returns>
bool Lexer::IsAtEnd()
{
	return mCursorPosition >= mSourceString.size();
}

/// <summary>
/// Check single symbols
/// </summary>
/// <param name="ch">Symbol</param>
void Lexer::CheckSingleSymbols(char ch)
{
	switch (ch)
	{
	case '{':
		AddToken(LexerTokenType::LeftBrace, "{");
		Advance();
		break;
	case '}':
		AddToken(LexerTokenType::RightBrace, "}");
		Advance();
		break;
	case '(':
		AddToken(LexerTokenType::LeftParen, "(");
		Advance();
		break;
	case ')':
		AddToken(LexerTokenType::RightParen, ")");
		Advance();
		break;
	case '=':
		Advance();
		if (PeekChar() == '=')
		{
			Advance();
			if (PeekChar() == '=') {
				Advance();
				AddToken(LexerTokenType::StrictEqual, "===");
			}
			else {
				AddToken(LexerTokenType::LooseEqual, "==");
			}
		}
		else {
			AddToken(LexerTokenType::Equal, "=");
		}
		break;
	case ',':
		AddToken(LexerTokenType::Comma, ",");
		Advance();
		break;
	case ':':
		AddToken(LexerTokenType::Colon, ":");
		Advance();
		break;
	case ';':
		AddToken(LexerTokenType::Semicolon, ";");
		Advance();
		break;
	case '.':
	{
		if (PeekChar(1) == '.' && PeekChar(2) == '.')
		{
			Advance();Advance();Advance(); // Eat 3 dots
			AddToken(LexerTokenType::Spread, "...");
			break;
		}
		AddToken(LexerTokenType::Dot, ".");
		Advance();

		break;
	}
	case '#':
		//AddToken(LexerTokenType::Hash, "#");
		Advance();
		break;
	case '-':
		AddToken(LexerTokenType::Minus, "-");
		Advance();
		break;
	case '?':
		AddToken(LexerTokenType::QuestionMark, "?");
		Advance();
		break;
	default:
		//Advance();
		break;
	}
}

/// <summary>
/// Check identifier
/// </summary>
bool Lexer::CheckIdentifier(char ch)
{
	if (std::isalpha(ch) || ch == '_')
	{
		// Get name
		std::string name = ReadWhile();
		if (name == "true" || name == "false")
			AddToken(LexerTokenType::Boolean, name);
		else
			AddToken(LexerTokenType::Identifier, name);

		return true;
	}

	return false;
}

/// <summary>
/// Check numbers
/// </summary>
/// <param name="ch">char</param>
/// <returns>true or false</returns>
bool Lexer::CheckNumber(char ch)
{
	// Число может начинаться с цифры или с '-', за которым следует цифра.
	// Одиночная точка БЕЗ цифры перед ней — не число.
	if (!std::isdigit(ch) && !(ch == '-' && std::isdigit(PeekChar(1))))
		return false;

	std::string result;
	if (PeekChar() == '-')
		result += Advance();

	while (mCursorPosition < mSourceString.size() &&
		(std::isdigit(PeekChar()) || PeekChar() == '.'))
	{
		result += Advance();
	}

	if (!result.empty())
	{
		AddToken(LexerTokenType::Number, result);
		return true;
	}

	return false;
}

/// <summary>
/// Check string
/// </summary>
/// <param name="ch"></param>
/// <returns></returns>
bool Lexer::CheckString(char ch)
{
	std::string str = "";

	if (ch == '\"' || ch == '\'')
	{
		char quote = ch;
		Advance(); // First '"' or '''

		while (!IsAtEnd() && PeekChar() != quote && PeekChar() != '\n')
		{
			str += Advance();
		}

		if (IsAtEnd() || PeekChar() == '\n')
		{
			Debug::PrintError("Unterminated string literal at line {}", mCursorPosition);
			return true;
		}
		else
		{
			// Eat last '"' or '''
			Advance();
		}
	}

	if (!str.empty())
	{
		AddToken(LexerTokenType::String, str);
		return true;
	}

	return false;
}

/// <summary>
/// Check boolean state
/// </summary>
/// <param name="ch"></param>
/// <returns></returns>
bool Lexer::CheckBoolean(std::string str)
{
	if (str == "true" || str == "false" ||
		str == "True" || str == "False")
	{
		return true;
	}

	return false;
}

/// <summary>
/// Check brackets
/// </summary>
/// <param name="ch"></param>
/// <returns></returns>
bool Lexer::CheckBrackets(char ch)
{
	if (ch == '[')
	{
		AddToken(LexerTokenType::LeftBracket, "[");
		Advance();
		return true;
	}

	if (ch == ']')
	{
		AddToken(LexerTokenType::RightBracket, "]");
		Advance();
		return true;
	}

	return false;
}


std::string Lexer::ReadRawBlock()
{
	int depth = 1;
	std::string body;
	while (mCursorPosition < mSourceString.size() && depth > 0)
	{
		char ch = PeekChar();
		if (ch == '{')
			depth++;

		if (ch == '}')
		{
			depth--; if (depth == 0)
				break;
		}

		if (ch == '\n') 
			mLine++;

		body += ch;

		Advance();
	}
	return body;
}