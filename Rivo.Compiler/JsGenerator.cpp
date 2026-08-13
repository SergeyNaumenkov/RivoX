/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	JsGenerator.cpp
 * Date		Created: 20.06.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		JavaScript code generator based on AST Nodes
 *****************************************************************************/

#include "Core/Debug.h"
#include "JsGenerator.h"

#include "ExpressionSerializer.h"

JavaScriptGenerator::JavaScriptGenerator()
{
	mAstRoot = nullptr;
	mJavaScriptMergedBundle = "";
}

JavaScriptGenerator::~JavaScriptGenerator()
{
}

/// <summary>
/// Initialize
/// </summary>
/// <param name="root">root node of AST</param>
/// <returns>return true if all initialized otherwise false</returns>
bool JavaScriptGenerator::Initialize(RootNode* root)
{
	if (!root)
	{
		Debug::PrintError("JSGenerator: Failed start JavaScript Generator because root node of AST is nullptr!");
		return false;
	}

	mAstRoot = root;

	return true;
}

/// <summary>
/// Set JS bundle from includes
/// </summary>
/// <param name="bundle"></param>
void JavaScriptGenerator::SetJavaScriptBundle(std::string bundle)
{
	mJavaScriptMergedBundle = bundle;
}

/// <summary>
/// Set compiled AST from component includes
/// </summary>
/// <param name="nodes"></param>
void JavaScriptGenerator::SetIncludeComponentNodes(std::unordered_map<std::string, RootNode*> nodes)
{
	mCompiledNodes = nodes;
}

/// <summary>
/// Generate
/// </summary>
/// <returns>Compiled JavaScript string based on AST</returns>
std::string JavaScriptGenerator::StartGenerator()
{
	std::string output = "";

	// Generate components
	output += GenerateComponents();

	// Generate view
	output += "\n";
	output += GenerateRender();

	// Generate Script 
	output += GenerateScripts();

	if (!mJavaScriptMergedBundle.empty())
	{
		output += mJavaScriptMergedBundle;
		output += "\n";
	}

	return output;
}

/// <summary>
/// Generate render function from view section in AST
/// </summary>
/// <returns>Compiled JS string</returns>
std::string JavaScriptGenerator::GenerateRender()
{
	if (!mAstRoot->mViewState)
	{
		Debug::PrintError("Failed generate render! Main View is not exist!");
		return "-1";
	}

	JSCodeWriter writer;

	// Write render function
	writer.WriteFunction("render", {}, [&]
		{
			// Write return
			writer.WriteReturn([&] {
				// Write array
				writer.WriteArray([&] {
					// Write vnode
					auto* rootElement = static_cast<ASTViewElementNode*>(mAstRoot->mViewState);
					writer.WriteItems(rootElement->children, [&](auto& child) {
						return RecursiveParseViewNode(child);
						});
					});
				});
		});

	return writer.GetString();
}

std::string EscapeJsString(const std::string& raw)
{
	std::string result;
	result.reserve(raw.size());
	for (char c : raw)
	{
		switch (c)
		{
		case '\n':
			result += "\\n";
			break;
		case '\r':
			result += "\\r";
			break;
		case '\t':
			result += "\\t";
			break;
		case '"':
			result += "\\\"";
			break;
		case '\\':
			result += "\\\\";
			break;
		case '\'':
			result += "\\'";
			break;
		default: result += c;
		}
	}
	return result;
}

std::string MakeArrowFunction(std::string expr)
{
	return "() => " + expr;
}

std::string JavaScriptGenerator::RecursiveParseViewNode(ASTViewNode* viewNode, GeneratorContext ctx)
{
	auto* view = static_cast<ASTViewElementNode*>(viewNode);

	switch (view->nodeType)
	{
	case ASTViewNodeType::String:
		return "\'" + EscapeJsString(view->tag) + "\'";
	case ASTViewNodeType::Identifier:
	{
		return "" + EscapeJsString(view->tag) + "";
	}
	case ASTViewNodeType::Binding:
	{
		// if it static const - try find it
		auto staticVar = ctx.ResolveStaticVariable(view->tag);
		if (staticVar)
			return Rivox::Expression::Serialize(*staticVar);

		// Check local bindings
		for (auto& localBind : ctx.GetLocalBindings())
		{
			if (localBind == view->tag)
				return view->tag;
		}

		return MakeArrowFunction(view->tag);
	}
	case ASTViewNodeType::If:
	{
		auto ifView = static_cast<ASTViewIfNode*>(viewNode);
		return mControlFlowGenerator.GenerateIfBlock(ifView, ctx, [this](ASTViewNode* child, GeneratorContext& ctx) { return RecursiveParseViewNode(child, ctx); });
	}
	case ASTViewNodeType::For:
	{
		auto forView = static_cast<ASTViewForNode*>(viewNode);
		return mControlFlowGenerator.GenerateForBlock(forView, ctx, [this](ASTViewNode* child, GeneratorContext& ctx) { return RecursiveParseViewNode(child, ctx); });
	}
	case ASTViewNodeType::Component:
		return mComponentGenerator.GenerateComponentCall(view, ctx);
	case ASTViewNodeType::Variable:
		return view->tag;
	case ASTViewNodeType::Element:
	{
		GeneratorContext currentContext(nullptr, mAstRoot);
		return mElementGenerator.GenerateElementCall(view, currentContext, [this](ASTViewNode* child, GeneratorContext& ctx) { return RecursiveParseViewNode(child, ctx); });
	}
	default:
		return std::string();
	}
}

/// <summary>
/// Generate components
/// </summary>
/// <returns></returns>
std::string JavaScriptGenerator::GenerateComponents()
{
	std::string outComponentString = "";

	for (const auto& [name, component] : mCompiledNodes)
	{
		GeneratorContext currentContext(component->mComponentNode, mAstRoot);

		// Generate component function from compiled component nodes
		outComponentString += mComponentGenerator.GenerateComponentFunction(
			[this](ASTViewNode* child, GeneratorContext& ctx) { return RecursiveParseViewNode(child, ctx); },
			name,
			currentContext);
	}

	return outComponentString;
}

/// <summary>
/// Generate js scripts from script section in AST
/// </summary>
/// <returns>Compiled JavaScript String</returns>
std::string JavaScriptGenerator::GenerateScripts()
{
	auto scripts = mAstRoot->mScriptNode;

	std::string outputString = "";

	if (mAstRoot->mLocalScopeVariables) {
		auto localVars = mAstRoot->mLocalScopeVariables->refVariables;
		for (auto& [varName, varBody] : localVars)
		{
			outputString += "const " + varName + " = ";

			/*

				enum class ASTExpressionType
			{
				String,
				Number,
				Boolean,
				Identifier,
				MemberAccess,
				Array,
				Object,
				BinaryExpression
			};

			*/

			// Write initialize value
			switch (varBody.variableContent.type)
			{
			case ASTExpressionType::String:
				outputString += "Rivox.newString(" + Rivox::Expression::Serialize(varBody.variableContent) + ");";
				break;
			case ASTExpressionType::Boolean:
				outputString += "Rivox.newBoolean(" + Rivox::Expression::Serialize(varBody.variableContent) + ");";
				break;
			case ASTExpressionType::Array:
				outputString += "Rivox.newArray(" + Rivox::Expression::Serialize(varBody.variableContent) + ");";
				break;
			case ASTExpressionType::Number:
				outputString += "Rivox.newNumber(" + Rivox::Expression::Serialize(varBody.variableContent) + ");";
				break;
			default:
				break;
			}

			outputString += "\n";
		}
	}

	outputString += "\n";
	outputString += scripts ? scripts->scriptBody : "";
	return outputString;
}
