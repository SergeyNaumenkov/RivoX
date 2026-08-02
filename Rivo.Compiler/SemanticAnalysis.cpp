/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	SemanticAnalysis.cpp
 * Date		Created: 10.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Semantic Analysis for parsed AST
 *****************************************************************************/

#include <format>
#include "SemanticAnalysis.h"
#include "SemanticException.h"

#include "HtmlUtils.h"

SemanticAnalysis::SemanticAnalysis()
{
	mRootNode = nullptr;
}

SemanticAnalysis::~SemanticAnalysis()
{

}

/// <summary>
/// Start
/// </summary>
/// <param name="rootNode"></param>
void SemanticAnalysis::StartAnalysis(RootNode* rootNode)
{
	mRootNode = rootNode;
	AnalysisViewSection(rootNode->mViewState);
}

/// <summary>
/// Analysis View Section
/// </summary>
/// <param name="viewNode"></param>
void SemanticAnalysis::AnalysisViewSection(ASTViewNode* viewNode)
{
	if (viewNode->nodeType == ASTViewNodeType::Element)
	{
		auto* view = static_cast<ASTViewElementNode*>(viewNode);

		ValidateViewNode(view);

		for (auto& child : view->children)
		{
			AnalysisViewSection(child);
		}
	}
	else if(viewNode->nodeType == ASTViewNodeType::Component)
	{
		auto* component = static_cast<ASTViewElementNode*>(viewNode);

		if (std::isupper(component->tag[0]))
		{
			bool bFound = false;
			for (const auto& comp : mRootNode->mIncludeNode->includes)
			{
				if (component->tag == comp.includeAlias)
				{
					bFound = true;
					break;
				}
			}

			if (!bFound)
				throw SemanticException(
					RivoX::Diagnostics::SemanticErrorCode::VoidTagContainsChildren,
					std::format("Component '{}' was not found!", component->tag));
		}
	}
}

/// <summary>
/// Analysis Component
/// </summary>
/// <param name="viewNode"></param>
void SemanticAnalysis::AnalysisComponent(ASTViewNode* viewNode)
{

}

/// <summary>
/// Validate View Node
/// </summary>
/// <param name="node"></param>
void SemanticAnalysis::ValidateViewNode(ASTViewNode* node)
{
	auto* view = static_cast<ASTViewElementNode*>(node);

	if (view == nullptr)
		return;

	// Check void tags
	if (RivoX::HtmlUtils::IsVoidTag(view->tag))
	{
		// if tag is void 
		// check his childrens
		if (!view->children.empty())
		{
			throw SemanticException(
				RivoX::Diagnostics::SemanticErrorCode::VoidTagContainsChildren,
				std::format("void tag: '{}' can't contain children!", view->tag));
		}
	}
}