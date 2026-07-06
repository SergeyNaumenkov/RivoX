/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	Parser.cpp
 * Date		Created: 18.06.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Parser for tokens from lexer and build AST Tree
 *****************************************************************************/

#include "Core/Debug.h"
#include "Parser.h"

#include "Exceptions/ParserException.h"

/// <summary>
/// Print AST Script Node
/// </summary>
void DebugPrintScriptNode(ASTScriptNode* node)
{
	if (!node)
	{
		//Debug::PrintWarning("[AST] ScriptNode is null");
		return;
	}

	//Debug::PrintMessage("[AST] ScriptNode:");
	//Debug::PrintMessage("  body: {}", node->scriptBody);
}

/// <summary>
/// Print AST View Node recursively
/// </summary>
void DebugPrintViewNode(ASTViewNode* node, int depth = 0)
{
	if (!node) return;

	std::string indent(depth * 2, ' ');

	switch (node->nodeType)
	{
	case ASTViewNodeType::Element:
	{
		Debug::PrintMessage("{}[Element] <{}>", indent, node->tag);

		if (!node->props.empty())
		{
			for (auto& [key, val] : node->props)
				Debug::PrintMessage("{}  @{} = \"{}\"", indent, key, val);
		}

		for (auto* child : node->childrens)
			DebugPrintViewNode(child, depth + 1);

		break;
	}
	case ASTViewNodeType::String:
	{
		Debug::PrintMessage("{}[Text] \"{}\"", indent, node->tag);
		break;
	}
	case ASTViewNodeType::Variable:
	{
		Debug::PrintMessage("{}[Interpolation] {{{}}}", indent, node->tag);
		break;
	}
	}
}

/// <summary>
/// Print full AST Tree
/// </summary>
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
		for (auto* child : root->mViewState->childrens)
			DebugPrintViewNode(child, 1);
	}
	else
	{
		Debug::PrintWarning("[AST] ViewNode is null");
	}

	Debug::PrintMessage("==============================");
}

Parser::Parser()
{
	
}

Parser::~Parser()
{

}

/// <summary>
/// Start 
/// </summary>
/// <param name="tokens">Tokens from lexer</param>
RootNode* Parser::Start(std::vector<LexerToken> tokens)
{
	mParserCtx = tokens;

	RootNode* rootNode = new RootNode();

	auto token = mParserCtx.PeekToken();

	while (!mParserCtx.Check(LexerTokenType::EndOfFile))
	{
		if (mParserCtx.Check(LexerTokenType::Section))
		{
			auto sectionName = mParserCtx.Consume(LexerTokenType::Section).mToken;
			if (sectionName == "view")
			{
				rootNode->mViewState = mViewParser.Parse(mParserCtx);
				continue;
			}
			else if (sectionName == "includes")
			{
				rootNode->mIncludeNode = mIncludeParser.Parse(mParserCtx);
				continue;
			}
			else if (sectionName == "script")
			{
				rootNode->mScriptNode = mScriptSectionParser.Parse(mParserCtx);
				continue;
			}
		}

		mParserCtx.Advance();
	}

	//DebugPrintAST(rootNode);

	return rootNode;
}
