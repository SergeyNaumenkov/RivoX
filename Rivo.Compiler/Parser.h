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

#include "ParserContext.h"

// Sections
#include "IncludeParser.h"
#include "ScriptParser.h"
#include "ViewParser.h"
#include "ComponentParser.h"

// Analysis
#include "SemanticAnalysis.h"

class Parser
{
public:
	Parser();
	~Parser();

	// Start 
	RootNode* Start(std::vector<LexerToken> tokens);

protected:

private:
	ParserContext mParserCtx;

	ScriptParser mScriptSectionParser;
	IncludeParser mIncludeParser;
	ViewParser mViewParser;
	ComponentParser mComponentParser;
};