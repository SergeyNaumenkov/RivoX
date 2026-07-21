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

#include "Exceptions/ParserException.h"

 // Only for debug
#include "ParserDebugUtils.h"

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
	mParserCtx = tokens;

	RootNode* rootNode = new RootNode();
	auto token = mParserCtx.PeekToken();

	while (!mParserCtx.Check(LexerTokenType::EndOfFile))
	{
		if (mParserCtx.Check(LexerTokenType::Section))
		{
			auto sectionName = mParserCtx.Consume(LexerTokenType::Section).mToken;
			if (sectionName == "view")
			{
				rootNode->mViewState = mViewParser.Parse(mParserCtx);
				continue;
			}
			else if (sectionName == "includes")
			{
				rootNode->mIncludeNode = mIncludeParser.Parse(mParserCtx);
				continue;
			}
			else if (sectionName == "script")
			{
				rootNode->mScriptNode = mScriptSectionParser.Parse(mParserCtx);
				continue;
			}
			else if (sectionName == "component") // Start parse component
			{
				rootNode->mComponentNode = mComponentParser.Parse(mParserCtx);
				continue;
			}
		}

		mParserCtx.Advance();
	}

	// Print AST 
	//RivoX::ParserDebugFunctions::DebugPrintAST(rootNode);

	return rootNode;
}
