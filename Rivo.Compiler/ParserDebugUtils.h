/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	ParserDebugUtils.h
 * Date		Created: 10.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Debug functions for Parser
 *****************************************************************************/

#pragma once

#include "ASTNodes.h"

namespace RivoX::ParserDebugFunctions
{
	// Print AST Script Node
	static void DebugPrintScriptNode(ASTScriptNode* node);

	// Print AST View Node recursively
	static void DebugPrintViewNode(ASTViewNode* node, int depth = 0);

	// Print full AST Tree
	static void DebugPrintAST(RootNode* root);
}