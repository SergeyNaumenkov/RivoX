/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	ViewParser.h
 * Date		Created: 06.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		View parser for AST Include Node
 *****************************************************************************/

#pragma once

#include "ASTNodes.h"
#include "ParserContext.h"

class ViewParser
{
public:
	ViewParser();
	~ViewParser();

	// Parse view section
	ASTViewNode* Parse(ParserContext& ctx, LocalVariableScope* localVarScope = nullptr);

private:
	// Parse childrens from view
	ASTViewNode* ParseViewChildrens(ParserContext& ctx);

	// Parse attributes
	void ParseElementAttributes(ParserContext& ctx, ASTViewElementNode*& view);

	// Parse element childrens
	void ParseElementChildrens(ParserContext& ctx, ASTViewElementNode*& view);

	// Parse if section
	ASTViewNode* ParseIfSection(ParserContext& ctx);

	// Parse for section
	ASTViewNode* ParseForSection(ParserContext& ctx);

	// Parse inline component
	ASTViewNode* ParseInlineComponent(ParserContext& ctx);

	LocalVariableScope* mLocalScopeVariables;
};
