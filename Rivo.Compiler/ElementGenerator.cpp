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

	writer.WriteCallExpression("h")
		.WriteItem("'" + astViewNode->tag + "'") // Write tag name
		.WriteItem([&] // Write props
			{
				writer.WriteObject([&]
					{
						for (auto& prop : astViewNode->props)
							WriteElementProps(prop, writer, ctx);
					});
			})
		.WriteItems(astViewNode->childrens, [&](auto& child)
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
	switch (prop.type)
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
	}
}