/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	ControlFlowGenerator.h
 * Date		Created: 21.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Generator for @if @for and etc directives
 *****************************************************************************/

#pragma once

#include <string>
#include <functional>

#include "ASTNodes.h"

#include "GeneratorContext.h"

class ControlFlowGenerator
{
public:
	ControlFlowGenerator();
	~ControlFlowGenerator();

	// Generate @if block
	std::string GenerateIfBlock(ASTViewNode* astViewNode, GeneratorContext& ctx, std::function<std::string(ASTViewNode*, GeneratorContext&)> recursiveParseViewNode);

	// Generate @for block
	std::string GenerateForBlock(ASTViewNode* astViewNode, GeneratorContext& ctx, std::function<std::string(ASTViewNode*, GeneratorContext&)> recursiveParseViewNode);
private:

};