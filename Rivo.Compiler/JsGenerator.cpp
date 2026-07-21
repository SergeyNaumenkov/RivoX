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
					writer.WriteItems(mAstRoot->mViewState->childrens, [&](auto& child) {
						return RecursiveParseViewNode(child);
						});
					});
				});
		});

	return writer.GetString();
}

std::string JavaScriptGenerator::RecursiveParseViewNode(ASTViewNode* viewNode, ASTComponent* currentComponent)
{
	switch (viewNode->nodeType)
	{
	case ASTViewNodeType::String:
		return "\'" + viewNode->tag + "\'";
	case ASTViewNodeType::Identifier:
		return "" + viewNode->tag + "";
	case ASTViewNodeType::Binding:
		return viewNode->tag;
	case ASTViewNodeType::If:
		return mControlFlowGenerator.GenerateIfBlock(viewNode, currentComponent, [this](ASTViewNode* child, ASTComponent* currentComponent) { return RecursiveParseViewNode(child, currentComponent); });
	case ASTViewNodeType::For:
		return mControlFlowGenerator.GenerateForBlock(viewNode, currentComponent, [this](ASTViewNode* child, ASTComponent* currentComponent) { return RecursiveParseViewNode(child, currentComponent); });
	case ASTViewNodeType::Component:
		return mComponentGenerator.GenerateComponentCall(viewNode);
	case ASTViewNodeType::Variable:
		return viewNode->tag;
	case ASTViewNodeType::Element:
		return mElementGenerator.GenerateElementCall(viewNode, currentComponent, [this](ASTViewNode* child, ASTComponent* currentComponent) { return RecursiveParseViewNode(child, currentComponent); });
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
		// Generate component function from compiled component nodes
		outComponentString += mComponentGenerator.GenerateComponentFunction(
			[this](ASTViewNode* child, ASTComponent* currentComponent) { return RecursiveParseViewNode(child, currentComponent); },
			name,
			component->mComponentNode);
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
	std::string output = scripts ? scripts->scriptBody : "";

	// insert script from compiled components
	for (auto& cmp : mCompiledNodes)
	{
		auto node = cmp.second->mScriptNode;
		if (node)
		{
			output += node->scriptBody + '\n';
		}
	}

	return output;
}
