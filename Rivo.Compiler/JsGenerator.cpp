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

void DebugPrintJson(const json& node)
{
	Debug::PrintMessage("JSON: \n{}", node.dump(4));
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

	//json tree
	json renderTree = json::array();

	// Generate json tree
	for (auto& child : view->childrens)
		renderTree.push_back(RecursiveViewNodeJson(child));

	// apply to string
	output += renderTree[0].dump(4) + ";";

	output += "\n}";
	return output;
}

json JavaScriptGenerator::RecursiveViewNodeJson(ASTViewNode* viewNode)
{
	if (viewNode->nodeType == ASTViewNodeType::String)
	{
		json node;
		node["type"] = "text";
		node["value"] = viewNode->tag;
		return node;
	}
	else if (viewNode->nodeType == ASTViewNodeType::Binding)
	{
		json node;
		node["type"] = "binding";
		node["key"] = viewNode->tag;
		return node;
	}
	else if (viewNode->nodeType == ASTViewNodeType::If)
	{
		json node;

		node["type"] = "if";
		node["condition"] = viewNode->condition;

		// Childs
		json childs = json::array();
		for (auto& child : viewNode->childrens)
			childs.push_back(RecursiveViewNodeJson(child));

		node["children"] = childs;

		return node;
	}
	else if (viewNode->nodeType == ASTViewNodeType::For)
	{
		json node;

		node["type"] = "for";
		node["item"] = viewNode->item;
		node["list"] = viewNode->list;

		// Childs
		json childs = json::array();
		for (auto& child : viewNode->childrens)
			childs.push_back(RecursiveViewNodeJson(child));

		node["children"] = childs;

		return node;
	}
	else if (viewNode->nodeType == ASTViewNodeType::Element)
	{
		json node;

		// tag of element
		node["tag"] = viewNode->tag;

		// apply props
		json props = json::object();
		for (auto& [key, val] : viewNode->props)
		{
			props[key] = val;
		}
		node["props"] = props;

		// get childs
		json childs = json::array();
		for (auto& child : viewNode->childrens)
			childs.push_back(RecursiveViewNodeJson(child));

		node["children"] = childs;

		return node;
	}

	return json();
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
