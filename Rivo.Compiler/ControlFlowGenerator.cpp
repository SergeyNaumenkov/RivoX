/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	ControlFlowGenerator.cpp
 * Date		Created: 21.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Generator for @if @for and etc directives
 *****************************************************************************/

#include "ControlFlowGenerator.h"

// include js code writer
#include "JSCodeWriter.h"

ControlFlowGenerator::ControlFlowGenerator()
{

}

ControlFlowGenerator::~ControlFlowGenerator()
{

}

/// <summary>
/// Generate @if block
/// </summary>
/// <returns></returns>
std::string ControlFlowGenerator::GenerateIfBlock(ASTViewNode* astViewNode, ASTComponent* currentComponent, std::function<std::string(ASTViewNode*, ASTComponent*)> recursiveParseViewNode)
{
	// Get list name
	auto condition = astViewNode->condition;
	JSCodeWriter writer;

	// Generate Rivox if block for vnode
	writer.WriteCallExpression("Rivox.rvxIfBlock")
		.WriteItem(condition + ",") // insert condition name
		.WriteArrow({ "item", "index" }, [&] // Create arrow function
			{
				writer.WriteArray([&]
					{
						writer.WriteItems(astViewNode->childrens, [&](auto& child)
							{
								return recursiveParseViewNode(child, currentComponent);
							});
					});
			})
		.WriteEndCallExpression();

	return writer.GetString();
}

/// <summary>
/// Generate @for block
/// </summary>
/// <param name="astViewNode"></param>
/// <param name="recurviceParseViewNode"></param>
/// <returns></returns>
std::string ControlFlowGenerator::GenerateForBlock(ASTViewNode* astViewNode, ASTComponent* currentComponent, std::function<std::string(ASTViewNode*, ASTComponent*)> recursiveParseViewNode)
{
	JSCodeWriter writer;

	// Get list name 
	auto expList = astViewNode->list;

	// Generate @for block in vnode
	writer.WriteCallExpression("Rivox.rvxForBlock")
		.WriteItem(expList + ",") // insert list name
		.WriteArrow({ "item", "index" }, [&] // generate arrow function with vnode child
			{
				writer.WriteArray([&]
					{
						writer.WriteItems(astViewNode->childrens, [&](auto& child)
							{
								return recursiveParseViewNode(child, currentComponent);
							});
					});
			})
		.WriteEndCallExpression();

	return writer.GetString();
}
