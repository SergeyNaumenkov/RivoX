/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	ElementGenerator.cpp
 * Date		Created: 21.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Generator for dom elements via rivox 'h' function
 *****************************************************************************/

#include "ElementGenerator.h"

#include "ExpressionSerializer.h"

ElementGenerator::ElementGenerator()
{

}

ElementGenerator::~ElementGenerator()
{

}

/// <summary>
/// Generate element call string
/// </summary>
/// <param name="astViewNode"></param>
/// <param name="recursiveParseViewNode"></param>
/// <returns></returns>
std::string ElementGenerator::GenerateElementCall(ASTViewNode* astViewNode, GeneratorContext& ctx, std::function<std::string(ASTViewNode*, GeneratorContext&)> recursiveParseViewNode)
{
	JSCodeWriter writer;

	auto view = static_cast<ASTViewElementNode*>(astViewNode);

	writer.WriteCallExpression("h")
		.WriteItem("'" + view->tag + "'") // Write tag name
		.WriteItem([&] // Write props
			{
				writer.WriteObject([&]
					{
						for (auto& prop : view->props)
							WriteElementProps(prop, writer, ctx);
					});
			})
		.WriteItems(view->children, [&](auto& child)
			{
				return recursiveParseViewNode(child, ctx);
			})
		.WriteEndCallExpression();

	return writer.GetString();
}


/*
	UTILS
*/
void ElementGenerator::WriteElementProps(ASTViewElementProp& prop, JSCodeWriter& writer, GeneratorContext& ctx)
{
	auto expr = Rivox::Expression::Serialize(prop.value);
	if (prop.isSpread)
	{
		auto spreadStatic = ctx.ResolveStaticVariable(expr);
		if (spreadStatic)
		{
			auto spredValue = spreadStatic.value();
			for (auto& [key, value] : spredValue.objectEntries)
				writer.WriteProperty(key).WriteRaw(Rivox::Expression::Serialize(value));

			return;
		}
	}

	if (prop.key == "onClick")
	{
		if (expr.find('(') != std::string::npos)
		{
			std::string lamba = "() => " + expr;
			expr = lamba;
		}
	}

	// If expr is Identifier - begin check in constant storage map
	if (prop.value.type == ASTExpressionType::Identifier)
	{
		auto constantValue = ctx.ResolveStaticVariable(prop.value.value);
		if (constantValue)
		{
			// FIXME 001: Fix this code. 
			// Now prop.type always is identifier,because expression in @static maybe a number.
			writer.WriteProperty(prop.key).WriteRaw(Rivox::Expression::Serialize(*constantValue));
		}
		else // just write as Identifier expression, because const storage is not found variable
		{
			writer.WriteProperty(prop.key).WriteRaw(expr);
		}
	}
	else
	{
		writer.WriteProperty(prop.key).WriteRaw(expr);
	}

	/*	switch (prop.type)
		{
		case ASTViewElementPropType::String:
			writer.WriteProperty(prop.key).WriteString(prop.value);
			break;
		case ASTViewElementPropType::Number:
			writer.WriteProperty(prop.key).WriteNumber(prop.value);
			break;
		case ASTViewElementPropType::Boolean:
			writer.WriteProperty(prop.key).WriteRaw(prop.value);
			break;
		case ASTViewElementPropType::Identifier:
		{
			auto constantValue = ctx.ResolveStaticContants(prop.value);
			if (constantValue)
			{
				// FIXME 001: Fix this code.
				// Now prop.type always is identifier,because expression in @static maybe a number.
				if (prop.type == ASTViewElementPropType::String)
					writer.WriteProperty(prop.key).WriteString(*constantValue);
				else
					writer.WriteProperty(prop.key).WriteString(*constantValue);
			}
			else
			{
				if (prop.type == ASTViewElementPropType::Identifier)
					writer.WriteProperty(prop.key).WriteRaw(prop.value);
				else
					writer.WriteProperty(prop.key).WriteString(prop.value);
			}
		}
		break;
		}*/
}