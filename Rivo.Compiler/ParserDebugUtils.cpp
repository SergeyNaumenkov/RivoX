/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	ParserDebugUtils.cpp
 * Date		Created: 10.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Debug functions for Parser
 *****************************************************************************/

#include "Core/Debug.h"
#include "ParserDebugUtils.h"

namespace RivoX::ParserDebugFunctions
{
	// Print AST Script Node
	void DebugPrintScriptNode(ASTScriptNode* node)
	{
		if (!node)
		{
			Debug::PrintWarning("[AST] ScriptNode is null");
			return;
		}

		Debug::PrintMessage("[AST] ScriptNode:");
		Debug::PrintMessage("  body: {}", node->scriptBody);
	}

	// Print AST View Node recursively
	void DebugPrintViewNode(ASTViewNode* node, int depth)
	{
		if (!node) return;

		std::string indent(depth * 2, ' ');

		switch (node->nodeType)
		{
		case ASTViewNodeType::Element:
		{
			//Debug::PrintMessage("{}[Element] <{}>", indent, node->tag);

			//if (!node->props.empty())
			//{
				/*for (auto& [key, val] : node->props)
					Debug::PrintMessage("{}  @{} = \"{}\"", indent, key, val);*/
			//}

			//for (auto* child : node->childrens)
			//	DebugPrintViewNode(child, depth + 1);

			break;
		}
		case ASTViewNodeType::String:
		{
			//Debug::PrintMessage("{}[Text] \"{}\"", indent, node->tag);
			break;
		}
		case ASTViewNodeType::Variable:
		{
			//Debug::PrintMessage("{}[Interpolation] {{{}}}", indent, node->tag);
			break;
		}
		}
	}

	// Print full AST Tree
	void DebugPrintAST(RootNode* root)
	{
		if (!root)
		{
			Debug::PrintError("[AST] RootNode is null!");
			return;
		}

		Debug::PrintMessage("========== AST TREE ==========");

		Debug::PrintMessage("------------------------------");

		DebugPrintScriptNode(root->mScriptNode);
		Debug::PrintMessage("------------------------------");

		if (root->mViewState)
		{
			Debug::PrintMessage("[AST] ViewNode:");
			//for (auto* child : root->mViewState->childrens)
			//	DebugPrintViewNode(child, 1);
		}
		else
		{
			Debug::PrintWarning("[AST] ViewNode is null");
		}

		Debug::PrintMessage("==============================");
	}

}