/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	SemanticAnalysis.h
 * Date		Created: 10.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Semantic Analysis for parsed AST
 *****************************************************************************/

#pragma once

#include "ASTNodes.h"

class SemanticAnalysis
{
public:
	SemanticAnalysis();
	~SemanticAnalysis();

	// Start
	void StartAnalysis(RootNode* rootNode);

private:
	// Analysis View Section
	void AnalysisViewSection(ASTViewNode* viewNode);

	// Analysis Component
	void AnalysisComponent(ASTViewNode* viewNode);

	// Validate View Node
	void ValidateViewNode(ASTViewNode* node);


	RootNode* mRootNode;
};