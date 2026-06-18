/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	Parser.cpp
 * Date		Created: 18.06.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Parser for tokens from lexer and build AST Tree
 *****************************************************************************/

#include "Core/Debug.h"
#include "Parser.h"

Parser::Parser()
{

}

Parser::~Parser()
{

}

/// <summary>
/// Start 
/// </summary>
/// <param name="tokens">Tokens from lexer</param>
RootNode* Parser::Start(std::vector<LexerToken> tokens)
{
	mLexerTokens = tokens;
	mCurrentIndex = 0;

	RootNode* rootNode = new RootNode();

	auto token = PeekToken();
	Debug::PrintMessage("Current token: {}", token.mToken);

	while (!Check(LexerTokenType::EndOfFile))
	{
		if (Check(LexerTokenType::Section))
		{
			auto sectionName = Consume(LexerTokenType::Section).mToken;
			if (sectionName == "view")
			{
				Debug::PrintMessage("Parser: Section 'view' is detected; Starting build AST Tree for this section");

				rootNode->mViewState = ParseViewSection();
				continue;
			}
			else if (sectionName == "state")
			{
				Debug::PrintMessage("Parser: Section 'state' is detected; Starting build AST Tree for this section");
				rootNode->mStateNode = ParseStateSection();

				continue;
			}
			else if (sectionName == "script")
			{
				Debug::PrintMessage("Parser: Section 'script' is detected; Starting build AST Tree for this section");

				ASTScriptNode* scriptNode = new ASTScriptNode();
				scriptNode->scriptBody = Consume(LexerTokenType::RawBlock).mToken;

				rootNode->mScriptNode = scriptNode;

				continue;
			}
		}

		Advance();
	}

	return rootNode;
}

/// <summary>
/// Get current token from vector
/// </summary>
/// <returns>Current lexer token from vector</returns>
LexerToken Parser::PeekToken()
{
	return mLexerTokens[mCurrentIndex];
}

/// <summary>
/// Move token cursor 
/// </summary>
/// <returns>New token from vector</returns>
LexerToken Parser::Advance()
{
	return mLexerTokens[mCurrentIndex++];
}

LexerToken Parser::Consume(LexerTokenType expectedToken)
{
	if (!Check(expectedToken))
	{
		Debug::PrintWarning("Parser: error in Consume! implemenet me!");
		return LexerToken();
	}

	return Advance();
}

/// <summary>
/// Check current token
/// </summary>
/// <param name="type">Type of token</param>
/// <returns>true if current token equal type otherwise false</returns>
bool Parser::Check(LexerTokenType type)
{
	return PeekToken().mTokenType == type;
}

/// <summary>
/// Parse State Section
/// </summary>
ASTStateNode* Parser::ParseStateSection()
{
	Consume(LexerTokenType::LeftBrace);

	ASTStateNode* node = new ASTStateNode();

	while (!Check(LexerTokenType::RightBrace))
	{
		auto key = Consume(LexerTokenType::Identifier).mToken;
		Consume(LexerTokenType::Equal);

		std::string value;
		AstStateNodeValues nodeValue = {};

		// Check value type
		if (Check(LexerTokenType::String))
		{
			value = Consume(LexerTokenType::String).mToken;

			nodeValue.value = value;
			nodeValue.type = AstStateNodeValueTypes::String;
		}
		else if (Check(LexerTokenType::Number))
		{
			value = Consume(LexerTokenType::Number).mToken;

			nodeValue.value = value;
			nodeValue.type = AstStateNodeValueTypes::Number;
		}
		else
			Debug::PrintError("Parse: unknown variable type!");

		// Eat ;
		Consume(LexerTokenType::Semicolon);

		node->values[key] = nodeValue;

		Debug::PrintMessage("Token: {}; value: {}", key, value);
	}

	return node;
}

/// <summary>
/// Parse View Section
/// </summary>
/// <returns></returns>
ASTViewNode* Parser::ParseViewSection()
{
	Consume(LexerTokenType::LeftBrace);
	ASTViewNode* viewNode = new ASTViewNode();

	viewNode->tag = "__root__";
	viewNode->nodeType = ASTViewNodeType::Element;

	while (!Check(LexerTokenType::RightBrace))
	{
		viewNode->childrens.push_back(ParseChildrens());
	}

	return viewNode;
}

/// <summary>
/// Parse View childrens 
/// </summary>
/// <returns></returns>
ASTViewNode* Parser::ParseChildrens()
{
	auto viewChilds = new ASTViewNode();
	auto tag = Consume(LexerTokenType::Identifier).mToken;

	viewChilds->tag = tag;

	
	if (Check(LexerTokenType::LeftParen))
	{
		Consume(LexerTokenType::LeftParen);

		while (!Check(LexerTokenType::RightParen))
		{
			auto key = Consume(LexerTokenType::Identifier).mToken;
			Consume(LexerTokenType::Colon);

			std::string value;
			if (Check(LexerTokenType::String))
			{
				value = Consume(LexerTokenType::String).mToken;
			}

			viewChilds->props[key] = value;

			if (Check(LexerTokenType::Comma))
				Consume(LexerTokenType::Comma);
		}

		Consume(LexerTokenType::RightParen);
	}
	
	Consume(LexerTokenType::LeftBrace);

	while (!Check(LexerTokenType::RightBrace))
	{
		if (Check(LexerTokenType::Identifier))
		{
			viewChilds->childrens.push_back(ParseChildrens());
			continue;
		}
		else if (Check(LexerTokenType::String))
		{
			auto stringNode = new ASTViewNode();
			stringNode->nodeType = ASTViewNodeType::String;

			stringNode->tag = Consume(LexerTokenType::String).mToken;

			viewChilds->childrens.push_back(stringNode);

			continue;
		}

		Advance();
	}

	Consume(LexerTokenType::RightBrace);

	return viewChilds;
}
