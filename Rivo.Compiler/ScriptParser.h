/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	ScriptParser.h
 * Date		Created: 06.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Script parser for AST script section
 *****************************************************************************/

#pragma once

#include "ASTNodes.h"
#include "ParserContext.h"

class ScriptParser
{
public:
	ScriptParser();
	~ScriptParser();

	/// <summary>
	/// Start parse script section in AST
	/// </summary>
	/// <returns>AST Script Node</returns>
	ASTScriptNode* Parse(ParserContext& ctx);

private:

};