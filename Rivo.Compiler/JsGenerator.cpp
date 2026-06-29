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
/// Generate
/// </summary>
/// <returns>Compiled JavaScript string based on AST</returns>
std::string JavaScriptGenerator::StartGenerator()
{
	std::string output = "";

	// Generate state
	// No need more.
	//output = GenerateState();

	// Generate view
	output += "\n\n";
	output += GenerateRender();

	// Generate Script 
	output += "\n";
	output += GenerateScripts();

	return output;
}

/// <summary>
/// Generate variables from state section in AST
/// </summary>
/// <returns>Compiled js code</returns>
std::string JavaScriptGenerator::GenerateState()
{
	std::string js = "const state = {\n";

	auto state = mAstRoot->mStateNode;
	for (auto& [key, value] : state->values)
	{
		if (value.type == AstStateNodeValueTypes::String)
		{
			js += "\t" + key + ": " + "\"" + value.value + "\",\n";
		}
		else if (value.type == AstStateNodeValueTypes::Number)
		{
			js += "\t" + key + ": " + "" + value.value + ",\n";
		}
	}

	js += "};";

	return js;
}

/// <summary>
/// Generate render function from view section in AST
/// </summary>
/// <returns>Compiled JS string</returns>
std::string JavaScriptGenerator::GenerateRender()
{
	std::string output = "function render() {\n";
	output += "\treturn ";

	auto view = mAstRoot->mViewState;

	for (auto& child : view->childrens)
		output += RecursiveViewGenerate(child, 1);

	output += "\n}";
	return output;
}

std::string JavaScriptGenerator::RecursiveViewGenerate(ASTViewNode* viewNode, int depth)
{
	std::string indent(depth * 4, ' ');

	if (viewNode->nodeType == ASTViewNodeType::String)
	{
		return indent + "{ type: \"text\", value: \"" + viewNode->tag + "\" }";
	}
	else if (viewNode->nodeType == ASTViewNodeType::Binding)
	{
		return indent + "{ type: \"binding\", key: \"" + viewNode->tag + "\" }";
	}
	else if (viewNode->nodeType == ASTViewNodeType::If)
	{
		std::string output = indent + "{\n";
		output += indent + "    type: \"if\",\n";
		output += indent + "    condition: \"" + viewNode->condition + "\",\n";
		output += indent + "    children: [\n";

		for (auto& child : viewNode->childrens)
			output += RecursiveViewGenerate(child, depth + 2) + ",\n";

		output += indent + "    ]\n";
		output += indent + "}";
		return output;
	}
	else if (viewNode->nodeType == ASTViewNodeType::For)
	{
		std::string output = indent + "{\n";
		output += indent + "    type: \"for\",\n";
		output += indent + "    item: \"" + viewNode->item + "\",\n";
		output += indent + "    list: \"" + viewNode->list + "\",\n";
		output += indent + "    children: [\n";

		for (auto& child : viewNode->childrens)
			output += RecursiveViewGenerate(child, depth + 2) + ",\n";

		output += indent + "    ]\n";
		output += indent + "}";
		return output;
	}
	else if (viewNode->nodeType == ASTViewNodeType::Element)
	{
		std::string output = indent + "{\n";

		output += indent + "    tag: \"" + viewNode->tag + "\",\n";

		// Props
		output += indent + "    props: { ";
		size_t i = 0;
		for (auto& [key, val] : viewNode->props)
		{
			output += key + ": \"" + val + "\"";
			if (++i < viewNode->props.size())
				output += ", ";
		}
		output += " },\n";

		// Children
		output += indent + "    children: [\n";
		for (auto& child : viewNode->childrens)
			output += RecursiveViewGenerate(child, depth + 2) + ",\n";
		output += indent + "    ]\n";

		output += indent + "}";
		return output;
	}

	return "";
}

/// <summary>
/// Generate js scripts from script section in AST
/// </summary>
/// <returns>Compiled JavaScript String</returns>
std::string JavaScriptGenerator::GenerateScripts()
{
	auto scripts = mAstRoot->mScriptNode;
	std::string output = scripts ? scripts->scriptBody : "";
	return output;
}
