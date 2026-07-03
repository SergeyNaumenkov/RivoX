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

	// Generate view
	output += "\n\n";
	output += GenerateRender();

	// Generate Script 
	output += "\n";
	output += GenerateScripts();

	if (mJavaScriptMergedBundle != "")
	{
		output += "\n" + mJavaScriptMergedBundle;
		output += "\n";
	}

	return output;
}

void DebugPrintJson(const json& node)
{
	Debug::PrintMessage("JSON: \n{}", node.dump(4));
}

json JavaScriptGenerator::ExpandComponents(ASTViewNode* comp)
{
	auto it = mCompiledNodes.find(comp->tag);
	if (it != mCompiledNodes.end())
	{
		auto root = it->second;

		json nodes = json::array();
		
		// Save current props for components
		auto savedProps = mCurrentProps;
		mCurrentProps = comp->props;

		for (auto& astChild : root->mViewState->childrens)
		{
			auto element = RecursiveViewNodeJson(astChild);
			nodes.push_back(element);
		}

		mCurrentProps = savedProps;

		return nodes;
	}
	else
	{
		Debug::PrintWarning("Tag '{}' is not found in registered component table! Please Check @includes", comp->tag);
		return json();
	}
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

static json ResolvePropsBindingValue(const std::string& rawValue)
{
	// Если значение само обёрнуто в { } — это ссылка на state/props, а не литерал
	if (rawValue.size() >= 2 && rawValue.front() == '{' && rawValue.back() == '}')
	{
		std::string key = rawValue.substr(1, rawValue.size() - 2); // убрали { }
		return json{ {"type", "binding"}, {"key", key} }; // настоящий реактивный binding
	}

	// Обычный литерал — как раньше
	return json{ {"type", "text"}, {"value", rawValue} };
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
		if (viewNode->tag.rfind("props.", 0) == 0)
		{
			std::string propKey = viewNode->tag.substr(6);
			auto propIt = mCurrentProps.find(propKey);

			if (propIt != mCurrentProps.end())
				return ResolvePropsBindingValue(propIt->second); // <-- вот тут разница

			return json{ {"type", "text"}, {"value", ""} };
		}

		return json{ {"type", "binding"}, {"key", viewNode->tag} };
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
		// Check component in registed list
		if (std::isupper(viewNode->tag[0]))
		{
			return ExpandComponents(viewNode);
		}

		json node;

		// tag of element
		node["tag"] = viewNode->tag;

		// apply props
		json props = json::object();
		for (auto& [key, val] : viewNode->props)
		{
			if (val.size() >= 2 && val.front() == '{' && val.back() == '}')
			{
				std::string inner = val.substr(1, val.size() - 2); // убрали { }

				if (inner.rfind("props.", 0) == 0)
				{
					std::string propKey = inner.substr(6);
					auto it = mCurrentProps.find(propKey);
					props[key] = (it != mCurrentProps.end()) ? it->second : "";
				}
				else
				{
					// this reference to the usual reactive state as an attribute
					// is not supported yet, we leave it as a stub
					props[key] = "";
				}
			}
			else
			{
				props[key] = val;
			}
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
