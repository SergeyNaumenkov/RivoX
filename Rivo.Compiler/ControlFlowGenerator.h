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

class ControlFlowGenerator
{
public:
	ControlFlowGenerator();
	~ControlFlowGenerator();

	// Generate @if block
	std::string GenerateIfBlock(ASTViewNode* astViewNode, ASTComponent* currentComponent, std::function<std::string(ASTViewNode*, ASTComponent*)> recursiveParseViewNode);

	// Generate @for block
	std::string GenerateForBlock(ASTViewNode* astViewNode, ASTComponent* currentComponent, std::function<std::string(ASTViewNode*, ASTComponent*)> recursiveParseViewNode);
private:

};