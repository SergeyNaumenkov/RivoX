/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	IncludeParser.cpp
 * Date		Created: 06.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Include parser for AST Include Node
 *****************************************************************************/

#include "IncludeParser.h"

IncludeParser::IncludeParser()
{
}

IncludeParser::~IncludeParser()
{
}

/// <summary>
/// Parse include section
/// </summary>
/// <param name="ctx"></param>
/// <returns></returns>
ASTIncludesNode* IncludeParser::Parse(ParserContext& ctx)
{
	// Eat {
	ctx.Consume(LexerTokenType::LeftBrace);

	auto includeNode = new ASTIncludesNode();
	
	// Parse until } token
	while (!ctx.Check(LexerTokenType::RightBrace))
	{
		while (!ctx.Check(LexerTokenType::LeftParen))
			ctx.Advance();

		// Check (
		ctx.Consume(LexerTokenType::LeftParen);

		// Get include path string 
		auto includePath = ctx.Consume(LexerTokenType::String).mToken;

		// Remove // or \\ and .
		auto moveTo = includePath.find_last_of(".");
		auto ext = includePath.substr(moveTo + 1);

		// Save it 
		includeNode->includes.push_back(GetIncludeNodeFromContext(ext, includePath));

		// Eat
		ctx.Consume(LexerTokenType::RightParen); // )
		ctx.Consume(LexerTokenType::Semicolon); // ;	
	}

	return includeNode;
}

/// <summary>
/// Get AST include node based on ctx data
/// </summary>
/// <param name="extension"></param>
/// <returns></returns>
ASTIncludeNode IncludeParser::GetIncludeNodeFromContext(std::string extension, std::string includePath)
{
	ASTIncludeNode incNode = {};

	// component
	if (extension == "rvx")
	{
		incNode.type = ASTIncludeType::Component;
	}
	// Style
	else if (extension == "css")
	{
		incNode.type = ASTIncludeType::StyleSheet;
	}
	// Script
	else if (extension == "js")
	{
		incNode.type = ASTIncludeType::Script;
	}
	// ? wtf
	else
	{
		incNode.type = ASTIncludeType::Unknown;
	}

	incNode.path = includePath;

	return incNode;
}
