/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	IncludeParser.h
 * Date		Created: 06.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Include parser for AST Include Node
 *****************************************************************************/

#pragma once

#include "ASTNodes.h"
#include "ParserContext.h"

class IncludeParser
{
public:
	IncludeParser();
	~IncludeParser();

	// Parse include section
	ASTIncludesNode* Parse(ParserContext& ctx);

	// Get AST include node based on ctx data
	ASTIncludeNode GetIncludeNodeFromContext(std::string extension, std::string includePath);

private:
	
};