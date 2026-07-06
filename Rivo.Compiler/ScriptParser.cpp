/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	ScriptParser.cpp
 * Date		Created: 06.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Script parser for AST script section
 *****************************************************************************/

#include "ScriptParser.h"

ScriptParser::ScriptParser()
{
}

ScriptParser::~ScriptParser()
{
}

/// <summary>
/// Start parse script section in AST
/// </summary>
/// <returns>AST Script Node</returns>
ASTScriptNode* ScriptParser::Parse(ParserContext& ctx)
{
	auto scriptNode = new ASTScriptNode();
	scriptNode->scriptBody = ctx.Consume(LexerTokenType::RawBlock).mToken;

	return scriptNode;
}
