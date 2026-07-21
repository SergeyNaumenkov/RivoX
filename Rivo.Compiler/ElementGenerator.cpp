#include "ElementGenerator.h"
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
std::string ElementGenerator::GenerateElementCall(ASTViewNode* astViewNode, ASTComponent* currentComponent, std::function<std::string(ASTViewNode*, ASTComponent*)> recursiveParseViewNode)
{
	JSCodeWriter writer;

	writer.WriteCallExpression("h")
		.WriteItem("'" + astViewNode->tag + "'") // Write tag name
		.WriteItem([&] // Write props
			{
				writer.WriteObject([&]
					{
						for (auto& prop : astViewNode->props)
							WriteElementProps(prop, writer, currentComponent);
					});
			})
		.WriteItems(astViewNode->childrens, [&](auto& child)
			{
				return recursiveParseViewNode(child, currentComponent);
			})
		.WriteEndCallExpression();

	return writer.GetString();
}


/*
	UTILS
*/
void ElementGenerator::WriteElementProps(ASTViewElementProp& prop, JSCodeWriter& writer, ASTComponent* currentComponent)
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
		// Get from @static section
		if (currentComponent)
		{
			auto it = currentComponent->mConstants->mConstants.find(prop.value);
			if (it != currentComponent->mConstants->mConstants.end())
			{
				if(prop.type == ASTViewElementPropType::String)
					writer.WriteProperty(prop.key).WriteString(it->second);
				else 
					writer.WriteProperty(prop.key).WriteString(it->second);
			}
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