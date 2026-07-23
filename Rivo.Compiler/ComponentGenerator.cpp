/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	ComponentGenerator.cpp
 * Date		Created: 21.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Generator for components
 *****************************************************************************/

#include "ComponentGenerator.h"

ComponentGenerator::ComponentGenerator()
{

}

ComponentGenerator::~ComponentGenerator()
{

}

/// <summary>
/// Generate component for insert in vnode
/// </summary>
/// <param name="astViewNode"></param>
/// <returns></returns>
std::string ComponentGenerator::GenerateComponentCall(ASTViewNode* astViewNode)
{
	JSCodeWriter writer;

	writer.WriteCallExpression("h")
		.WriteItem(astViewNode->tag + ",")
		.WriteObject([&]
			{
				for (auto& prop : astViewNode->props)
					WriteComponentCallProps(prop, writer);
			})
		.WriteEndCallExpression();

	return writer.GetString();
}

std::string SerializePropArray(std::vector<ASTComponentProp> array)
{
	std::string out = "[";
	int index = 0;
	for (const auto& arr : array)
	{
		if (index > 0)
			out += ", ";

		switch (arr.type)
		{
		case ASTComponentProp::PropType::String:
			out += "\'" + arr.propValue + "\'";
		default:
			break;
		}

		index++;
	}

	out += "]";
	return out;
}

std::string SerializePropArray(std::vector<ASTViewElementProp> array)
{
	std::string out = "[";
	int index = 0;
	for (const auto& arr : array)
	{
		if (index > 0)
			out += ", ";

		switch (arr.type)
		{
		case ASTViewElementPropType::String:
			out += "\'" + arr.key + "\'";
		default:
			break;
		}

		index++;
	}

	out += "]";
	return out;
}

/// <summary>
/// Generate component function for insert in javascript index file
/// </summary>
/// <param name="compiledNodes"></param>
/// <param name="recursiveParseViewNode"></param>
/// <returns></returns>
std::string ComponentGenerator::GenerateComponentFunction(std::function<std::string(ASTViewNode*, GeneratorContext&)> recursiveParseViewNode, std::string componentName, GeneratorContext& ctx)
{
	JSCodeWriter writer;

	auto componentNode = ctx.GetCurrentComponent();

	// Prepare script section 
	auto scrBody = componentNode->mScriptNode ? componentNode->mScriptNode->scriptBody : "";

	// if @prop section in declare - get alias name
	// and pass in function args
	std::vector<std::string> functionArgs;
	if (componentNode->mProps)
		functionArgs.push_back(componentNode->mProps->mAliasName);

	writer.WriteFunction(componentName, { functionArgs }, [&]
		{
			if (componentNode->mProps)
			{
				writer.WriteAssignment(componentNode->mProps->mAliasName, [&]
					{
						writer.WriteObject([&]
							{
								for (const auto& [key, prop] : componentNode->mProps->mProps)
								{
									writer.WriteProperty(key);

									if (prop.type == ASTComponentProp::PropType::String)
										writer.WriteString(prop.propValue);
									else if (prop.type == ASTComponentProp::PropType::Array)
										writer.WriteRaw(SerializePropArray(prop.arrayElement));
									else
										writer.WriteRaw(prop.propValue);
								}

								writer.WriteSpread(componentNode->mProps->mAliasName);
							});
					});
			}

			writer.WriteRaw(scrBody);

			writer.WriteReturnObject([&]
				{
					writer.WriteProperty("type");
					writer.WriteString("component");

					writer.WriteMethod("setup", [&] {});

					writer.WriteMethod("render", [&]
						{
							writer.WriteReturn([&]
								{
									if (!componentNode->mViewState)
										return;

									for (auto& child : componentNode->mViewState->childrens)
									{
										writer.WriteRaw(recursiveParseViewNode(child, ctx));
										componentNode = nullptr;
									}
								});
						});

					writer.WriteMethod("onMount", [&] {});
				});
		});


	return writer.GetString();
}

/*
	UTILS
*/
void ComponentGenerator::WriteComponentCallProps(ASTViewElementProp& prop, JSCodeWriter& writer)
{
	switch (prop.type)
	{
	case ASTViewElementPropType::String:
		writer.WriteProperty(prop.key)
			.WriteString(prop.value);
		break;
	case ASTViewElementPropType::Array:
		writer.WriteProperty(prop.key)
			.WriteRaw(SerializePropArray(prop.arrayElements));
		break;
	case ASTViewElementPropType::Identifier:
		writer.WriteProperty(prop.key)
			.WriteRaw(prop.value);
		break;
	case ASTViewElementPropType::Number:
		writer.WriteProperty(prop.key)
			.WriteNumber(prop.value);
		break;
	}
}