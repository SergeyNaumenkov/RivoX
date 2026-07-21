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
	// Generate component snippet functios
	std::string componentString = "";
	/*	for (const auto& [key, value] : mCompiledNodes)
		{
			componentString += "function " + key + "(props) {\n";
			componentString += "\treturn ";

			// Generate js string from ast
			int compChildIndex = 0;
			for (auto& child : value->mViewState->childrens)
			{
				if (compChildIndex > 0)
					componentString += ", ";

				componentString += RecursiveViewNodeJson(child);

				compChildIndex++;
			}

			componentString += "\n}\n";
		}*/

	std::string output = componentString + "\n";
	output += "function render() {\n";
	output += "\treturn ";

	auto view = mAstRoot->mViewState;

	//json tree
	json renderTree = json::array();

	// Generate json tree
	for (auto& child : view->childrens)
		output += RecursiveViewNodeJson(child);

	// apply to string
	//output += renderTree[0].dump(4) + ";";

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

std::string JavaScriptGenerator::RecursiveViewNodeJson(ASTViewNode* viewNode)
{
	if (viewNode->nodeType == ASTViewNodeType::String)
	{
		return "\'" + viewNode->tag + "\'";
	}
	else if (viewNode->nodeType == ASTViewNodeType::Identifier)
	{
		return "Test";
	}
	else if (viewNode->nodeType == ASTViewNodeType::Binding)
	{
		return "" + viewNode->tag;
	}
	else if (viewNode->nodeType == ASTViewNodeType::If)
	{
		auto exp = viewNode->condition;

		mJSCodeWriter.WriteCallExpression("Rivox.rvxIfBlock")
			.WriteArguments(exp)
			.WriteArrow({}, [&]
				{
					mJSCodeWriter.BeginArray();

					for (auto& child : viewNode->childrens)
					{
						mJSCodeWriter.WriteItem(RecursiveViewNodeJson(child));
					}

					mJSCodeWriter.EndArray();

				})
			.WriteEndCallExpression();

		auto s = mJSCodeWriter.GetString();
		mJSCodeWriter.Reset();

		return s;
	}
	else if (viewNode->nodeType == ASTViewNodeType::For)
	{
		auto exp = viewNode->item;
		auto expList = viewNode->list;

		mJSCodeWriter.WriteCallExpression("Rivox.rvxForBlock")
			.WriteArguments(expList)
			.WriteArrow({ "item", "index" }, [&]
				{
					mJSCodeWriter.BeginArray();

					for (auto& child : viewNode->childrens)
					{
						mJSCodeWriter.WriteItem(RecursiveViewNodeJson(child));
					}

					mJSCodeWriter.EndArray();
				})
			.WriteEndCallExpression();

		auto s = mJSCodeWriter.GetString();
		mJSCodeWriter.Reset();

		return s;
	}
	else if (viewNode->nodeType == ASTViewNodeType::Component)
	{
		// Build Dynamic component
		// uses JS Rivox API
		if (viewNode->tagType == ASTViewElementTagType::Identifier)
		{
			std::string component = "Rivox.mountDynamicComponent(" + viewNode->tag + ")";
			return component;
		}
		else
		{
			std::string component = "({";

			int index = 0;
			for (auto& prop : viewNode->props)
			{
				if (index > 0)
					component += ",";

				auto key = prop.key;
				auto value = prop.value;

				if (prop.type == ASTViewElementPropType::String)
					component += key + ": \'" + value + "\'";
				else
					component += key + ": " + value + "";

				index++;
			}

			component += "})";

			return viewNode->tag + component;
		}
	}
	else if (viewNode->nodeType == ASTViewNodeType::Variable)
	{
		return viewNode->tag;
	}
	else if (viewNode->nodeType == ASTViewNodeType::Element)
	{
		std::string hString = "h(";

		// tag name
		hString += "\'" + viewNode->tag + "\',";

		// props
		hString += "{";
		bool first = true;
		for (auto& prop : viewNode->props)
		{
			if (!first)
				hString += ",";

			std::string propValue = "";
			switch (prop.type)
			{
			case ASTViewElementPropType::String:
				propValue = " '" + prop.value + "'";
				break;
			case ASTViewElementPropType::Number:
				propValue = " " + prop.value + "";
				break;
			case ASTViewElementPropType::Boolean:
				propValue = " " + prop.value + "";
				break;
			case ASTViewElementPropType::Identifier:
			{
				if (mCurrentComponent)
				{
					auto it = mCurrentComponent->mConstants->mConstants.find(prop.value);
					if (it != mCurrentComponent->mConstants->mConstants.end())
					{
						propValue = " \'" + it->second + "\'";
					}
					else
					{
						propValue = " " + prop.value + "";
					}
				}
				else {
					if (prop.type == ASTViewElementPropType::Identifier)
						propValue = " " + prop.value + "";
					else
						propValue = " \'" + prop.value + "\'";
				}
				break;
			}
			default:
				propValue = " " + prop.value + "";
				break;
			}

			hString += prop.key + ":" + propValue;

			first = false;
		}
		hString += "},";

		// Childs
		for (int i = 0; i < viewNode->childrens.size(); i++)
		{
			if (i != 0)
				hString += ",";

			auto ch = viewNode->childrens[i];
			hString += RecursiveViewNodeJson(ch);
		}

		// end h function
		hString += ")";

		return hString;
	}

	return json();
}

/// <summary>
/// Generate components
/// </summary>
/// <returns></returns>
std::string JavaScriptGenerator::GenerateComponents()
{
	std::string output;
	for (const auto& [name, component] : mCompiledNodes)
	{
		auto cmp = component->mComponentNode;

		output += "function ";

		// parse functino declaration
		if (cmp->mProps != nullptr)
		{
			output += name + "(" + cmp->mProps->mAliasName + ") {\n";

			// Insert prop table
			output += cmp->mProps->mAliasName + " = {\n";
			for (const auto& [key, prop] : cmp->mProps->mProps)
			{
				if (prop.type == ASTComponentProp::PropType::String)
					output += key + ": \'" + prop.propValue + "\',\n";
				else
					output += key + ": " + prop.propValue + ",\n";
			}

			output += "..." + cmp->mProps->mAliasName + "\n";
			output += "};\n";
		}
		else
			output += name + "() {\n";

		// parse 

		// Insert local scope script data
		if (cmp->mScriptNode)
			output += cmp->mScriptNode->scriptBody;

		output += "return {\n";
		output += "type: 'component',\n";

		// set setup function
		output += "setup() {\n";
		output += "},\n";

		output += "render() {\n return ";

		// Parse view section
		if (cmp->mViewState)
		{
			for (auto& child : cmp->mViewState->childrens)
			{
				mCurrentComponent = cmp;
				output += RecursiveViewNodeJson(child);
				mCurrentComponent = nullptr;
			}
		}

		output += "},\n";

		// on mount event
		output += "onMount() {\n";
		output += "}\n";

		output += "\n}}\n";

	}

	return output;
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
