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

#include "ExpressionSerializer.h"
#include "Lexer.h"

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
std::string ComponentGenerator::GenerateComponentCall(ASTViewNode* astViewNode, GeneratorContext& ctx)
{
	JSCodeWriter writer;

	auto view = static_cast<ASTViewElementNode*>(astViewNode);

	writer.WriteCallExpression("h")
		.WriteItem(view->tag + ",")
		.WriteObject([&]
			{
				for (auto& prop : view->props)
					WriteComponentCallProps(prop, writer,ctx);
			})
		.WriteEndCallExpression();

	return writer.GetString();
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

	std::string onMountBody = "";
	if (!scrBody.empty())
	{
		int pos = 0;

		while ((pos = scrBody.find("function", pos)) != std::string::npos)
		{
			pos += 8;

			while (pos < scrBody.size() && std::isspace(scrBody[pos]))
				pos++;

			std::string name;
			

			while (pos < scrBody.size() && std::isalnum(scrBody[pos]))
			{
				name += scrBody[pos];
				pos++;
			}

			if (name == "onMount")
			{
				// Eat ()
				pos += 2;

				// пропускаем пробелы
				while (pos < scrBody.size() && std::isspace(scrBody[pos]))
					pos++;

				// ожидаем {
				if (scrBody[pos] == '{')
				{
					pos++;

					int depth = 1;

					while (pos < scrBody.size() && depth > 0)
					{
						char c = scrBody[pos];

						if (c == '{')
						{
							depth++;
						}
						else if (c == '}')
						{
							depth--;
						}

						if (depth > 0)
							onMountBody += c;

						pos++;
					}
				}
			}

			Debug::PrintMessage("name: {}", name);
			Debug::PrintMessage("onMountBody: {}", onMountBody);
		}
	}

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
									auto expr = Rivox::Expression::Serialize(prop);
									writer.WriteProperty(key).WriteRaw(expr);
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
									auto view = static_cast<ASTViewElementNode*>(componentNode->mViewState);

									if (!view)
										return;

									for (auto& child : view->children)
									{
										writer.WriteRaw(recursiveParseViewNode(child, ctx));
										componentNode = nullptr;
									}
								});
						});

					writer.WriteMethod("onMount", [&] {
						if (!onMountBody.empty())
						{
							writer.WriteRaw(onMountBody);
						}
						});
				});
		});

	// Geneate exported inline vars
	auto crntCmpt = ctx.GetCurrentComponent();
	if (crntCmpt != nullptr)
	{
		for (auto& [name, staticVar] : crntCmpt->mScope.mStaticVars)
		{
			if (staticVar.isExported)
			{
				writer.WriteRaw(componentName + "." + name + " = ")
					.WriteRaw(Rivox::Expression::Serialize(staticVar.expression) + ";\n");
			}
		}
	}


	return writer.GetString();
}

/*
	UTILS
*/
void ComponentGenerator::WriteComponentCallProps(ASTViewElementProp& prop, JSCodeWriter& writer, GeneratorContext& ctx)
{
	// Get expression
	auto expr = Rivox::Expression::Serialize(prop.value);

	if (prop.value.type == ASTExpressionType::Identifier)
	{
		auto constantValue = ctx.ResolveStaticVariable(prop.value.value);
		if (constantValue)
		{
			writer.WriteProperty(prop.key).WriteRaw(Rivox::Expression::Serialize(*constantValue));
		}
		else
		{
			writer.WriteProperty(prop.key).WriteRaw(expr);
		}

	}
	else
	{
		writer.WriteProperty(prop.key).WriteRaw(expr);
	}
}