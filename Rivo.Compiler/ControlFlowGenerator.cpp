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

#include "ASTNodes.h"
#include "ControlFlowGenerator.h"

 // include js code writer
#include "JSCodeWriter.h"

#include "ExpressionSerializer.h"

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
std::string ControlFlowGenerator::GenerateIfBlock(ASTViewNode* astViewNode, GeneratorContext& ctx, std::function<std::string(ASTViewNode*, GeneratorContext&)> recursiveParseViewNode)
{
	const auto astIfBlock = static_cast<ASTViewIfNode*>(astViewNode);

	// Get list name
	auto condition = astIfBlock->condition;
	JSCodeWriter writer;

	// Generate Rivox if block for vnode
	writer.WriteCallExpression("Rivox.rvxIfBlock")
		.WriteItem(condition.value + ",") // insert condition name
		.WriteArrow({ "item", "index" }, [&] // Create arrow function
			{
				writer.WriteArray([&]
					{
						writer.WriteItems(astIfBlock->children, [&](auto& child)
							{
								return recursiveParseViewNode(child, ctx);
							});
					});
			});

	// Write @else block
	if (astIfBlock->elseChildren.size() > 0) {
		writer.WriteItem("");
		writer.WriteArrow({}, [&] {
			writer.WriteArray([&] {
				writer.WriteItems(astIfBlock->elseChildren, [&](auto& child) {
					return recursiveParseViewNode(child, ctx);
					});
				});
			});
	}
	else {
		writer.WriteItem("() => []");
	}


	writer.WriteEndCallExpression();

	return writer.GetString();
}

/// <summary>
/// Generate @for block
/// </summary>
/// <param name="astViewNode"></param>
/// <param name="recurviceParseViewNode"></param>
/// <returns></returns>
std::string ControlFlowGenerator::GenerateForBlock(ASTViewNode* astViewNode, GeneratorContext& ctx, std::function<std::string(ASTViewNode*, GeneratorContext&)> recursiveParseViewNode)
{
	const auto astForBlock = static_cast<ASTViewForNode*>(astViewNode);
	JSCodeWriter writer;

	// Get list name 
	auto expList = astForBlock->list;
	std::string forListVar = Rivox::Expression::Serialize(expList);

	if (auto staticVar = ctx.ResolveStaticVariable(expList.value))
	{
		forListVar = Rivox::Expression::Serialize(*staticVar);
	}

	ctx.AddLocalBinding("index");

	// Generate @for block in vnode
	writer.WriteCallExpression("Rivox.rvxForBlock")
		.WriteItem(forListVar + ",") // insert list name
		.WriteArrow({ "item", "index" }, [&] // generate arrow function with vnode child
			{
				writer.WriteArray([&]
					{
						writer.WriteItems(astForBlock->children, [&](auto& child)
							{
								return recursiveParseViewNode(child, ctx);
							});
					});
			})
		.WriteEndCallExpression();

	ctx.ClearAllLocalBindings();

	return writer.GetString();
}
