/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	ExpressionSerializer.h
 * Date		Created: 23.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Serialize data from ASTExpression struct and convert to js data type
 *****************************************************************************/

#pragma once

#include <string>

#include "ASTNodes.h"
#include "ParserContext.h"

namespace Rivox::Expression{

	// Serialize ASTExpression data
	// Convert to JavaScript data type
	std::string Serialize(const ASTExpression& expr);

	// Parse expression from ParserContext
	ASTExpression ParseExpression(ParserContext& ctx);

	// Parse token from ParserContext.
	// Helper function for @ParseExpression
	ASTExpression ParsePrimaryExpression(ParserContext& ctx);

	ASTExpression ParseMemberExpression(ParserContext& ctx);
}