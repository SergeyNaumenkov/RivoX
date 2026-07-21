/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	ComponentParser.h
 * Date		Created: 20.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Parser for @component section
 *****************************************************************************/

#pragma once

#include "ASTNodes.h"
#include "ParserContext.h"

#include "ScriptParser.h"
#include "ViewParser.h"

class ComponentParser
{
public:
	ComponentParser();
	~ComponentParser();

	// Parse @component section
	ASTComponent* Parse(ParserContext& ctx);

private:
	// Parse @props section
	ASTComponentProps* ParsePropsSection(ParserContext& ctx);

	// Parse @constants section
	ASTComponentConstants* ParseConstantsSection(ParserContext& ctx);

	ScriptParser mScriptParser;
	ViewParser mViewParser;
};