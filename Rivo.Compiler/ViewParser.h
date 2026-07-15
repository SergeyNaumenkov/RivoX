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
	ASTViewNode* Parse(ParserContext& ctx);

private:
	// Parse childrens from view
	ASTViewNode* ParseViewChildrens(ParserContext& ctx);

	// Parse attributes
	void ParseElementAttributes(ParserContext& ctx, ASTViewNode*& view);

	// Parse element childrens
	void ParseElementChildrens(ParserContext& ctx, ASTViewNode*& view);

	// Parse if section
	ASTViewNode* ParseIfSection(ParserContext& ctx, ASTViewNode*& view);

	// Parse for section
	ASTViewNode* ParseForSection(ParserContext& ctx, ASTViewNode*& view);

	// Parse inline component
	ASTViewNode* ParseInlineComponent(ParserContext& ctx, ASTViewNode*& view);
};
