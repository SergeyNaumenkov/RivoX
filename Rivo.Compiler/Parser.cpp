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

void DebugPrintStateNode(ASTStateNode* node)
{
	if (!node)
	{
		Debug::PrintWarning("[AST] StateNode is null");
		return;
	}

	Debug::PrintMessage("[AST] StateNode ({} variables):", node->values.size());
	for (auto& [key, val] : node->values)
	{
		std::string typeStr;
		switch (val.type)
		{
		case AstStateNodeValueTypes::String:  typeStr = "String";  break;
		case AstStateNodeValueTypes::Number:  typeStr = "Number";  break;
			//case AstStateNodeValueTypes::Boolean: typeStr = "Boolean"; break;
			/*case AstStateNodeValueTypes::Array:
			{
				typeStr = "Array[";
				for (size_t i = 0; i < val.arrayValues.size(); i++)
				{
					typeStr += val.arrayValues[i];
					if (i + 1 < val.arrayValues.size()) typeStr += ", ";
				}
				typeStr += "]";
				break;
			}*/
		}
		Debug::PrintMessage("  {} = {} ({})", key, val.value, typeStr);
	}
}

/// <summary>
/// Print AST Script Node
/// </summary>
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

	DebugPrintStateNode(root->mStateNode);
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
	mLexerTokens = tokens;
	mCurrentIndex = 0;

	RootNode* rootNode = new RootNode();

	auto token = PeekToken();
	Debug::PrintMessage("Current token: {}", token.mToken);

	while (!Check(LexerTokenType::EndOfFile))
	{
		if (Check(LexerTokenType::Section))
		{
			auto sectionName = Consume(LexerTokenType::Section).mToken;
			if (sectionName == "view")
			{
				Debug::PrintMessage("Parser: Section 'view' is detected; Starting build AST Tree for this section");

				rootNode->mViewState = ParseViewSection();
				continue;
			}
			else if (sectionName == "includes")
			{
				Debug::PrintMessage("Parser: Section 'includes' is detected; Starting build AST Tree for this section");

				rootNode->mIncludeNode = ParseIncludeSection();
			}
			// No need more.
			/*else if (sectionName == "state")
			{
				Debug::PrintMessage("Parser: Section 'state' is detected; Starting build AST Tree for this section");
				rootNode->mStateNode = ParseStateSection();

				continue;
			}*/
			else if (sectionName == "script")
			{
				Debug::PrintMessage("Parser: Section 'script' is detected; Starting build AST Tree for this section");

				ASTScriptNode* scriptNode = new ASTScriptNode();
				scriptNode->scriptBody = Consume(LexerTokenType::RawBlock).mToken;

				rootNode->mScriptNode = scriptNode;

				continue;
			}
		}

		Advance();
	}

	DebugPrintAST(rootNode);

	return rootNode;
}

/// <summary>
/// Get current token from vector
/// </summary>
/// <returns>Current lexer token from vector</returns>
LexerToken Parser::PeekToken()
{
	return mLexerTokens[mCurrentIndex];
}

/// <summary>
/// Move token cursor 
/// </summary>
/// <returns>New token from vector</returns>
LexerToken Parser::Advance()
{
	return mLexerTokens[mCurrentIndex++];
}

LexerToken Parser::Consume(LexerTokenType expectedToken)
{
	if (!Check(expectedToken))
	{
		Debug::PrintWarning("Parser: error in Consume! implemenet me!");
		return LexerToken();
	}

	return Advance();
}

/// <summary>
/// Check current token
/// </summary>
/// <param name="type">Type of token</param>
/// <returns>true if current token equal type otherwise false</returns>
bool Parser::Check(LexerTokenType type)
{
	return PeekToken().mTokenType == type;
}

/// <summary>
/// Get current token
/// </summary>
/// <returns></returns>
LexerToken Parser::GetCurrentToken()
{
	return mLexerTokens[mCurrentIndex];
}

/// <summary>
/// Parse State Section
/// </summary>
ASTStateNode* Parser::ParseStateSection()
{
	Consume(LexerTokenType::LeftBrace);

	ASTStateNode* node = new ASTStateNode();

	while (!Check(LexerTokenType::RightBrace))
	{
		auto key = Consume(LexerTokenType::Identifier).mToken;
		Consume(LexerTokenType::Equal);

		std::string value;
		AstStateNodeValues nodeValue = {};

		// Check value type
		if (Check(LexerTokenType::String))
		{
			value = Consume(LexerTokenType::String).mToken;

			nodeValue.value = value;
			nodeValue.type = AstStateNodeValueTypes::String;
		}
		else if (Check(LexerTokenType::Number))
		{
			value = Consume(LexerTokenType::Number).mToken;

			nodeValue.value = value;
			nodeValue.type = AstStateNodeValueTypes::Number;
		}
		else
			Debug::PrintError("Parse: unknown variable type!");

		// Eat ;
		Consume(LexerTokenType::Semicolon);

		node->values[key] = nodeValue;

		Debug::PrintMessage("Token: {}; value: {}", key, value);
	}

	return node;
}

/// <summary>
/// Parse Include Section
/// </summary>
/// <returns></returns>
ASTIncludesNode* Parser::ParseIncludeSection()
{
	Consume(LexerTokenType::LeftBrace);
	ASTIncludesNode* node = new ASTIncludesNode();

	while (!Check(LexerTokenType::LeftParen))
		Advance();

	Consume(LexerTokenType::LeftParen);

	node->includePath = Consume(LexerTokenType::String).mToken;

	Consume(LexerTokenType::RightParen);

	return node;
}

/// <summary>
/// Parse View Section
/// </summary>
/// <returns></returns>
ASTViewNode* Parser::ParseViewSection()
{
	Consume(LexerTokenType::LeftBrace);
	ASTViewNode* viewNode = new ASTViewNode();

	viewNode->tag = "__root__";
	viewNode->nodeType = ASTViewNodeType::Element;

	while (!Check(LexerTokenType::RightBrace))
	{
		viewNode->childrens.push_back(ParseChildrens());
	}

	return viewNode;
}

/// <summary>
/// Parse View childrens 
/// </summary>
/// <returns></returns>
ASTViewNode* Parser::ParseChildrens()
{
	auto viewChilds = new ASTViewNode();
	auto tag = Consume(LexerTokenType::Identifier).mToken;

	viewChilds->tag = tag;


	if (Check(LexerTokenType::LeftParen))
	{
		Consume(LexerTokenType::LeftParen);

		while (!Check(LexerTokenType::RightParen))
		{
			auto key = Consume(LexerTokenType::Identifier).mToken;
			Consume(LexerTokenType::Colon);

			std::string value;
			if (Check(LexerTokenType::String))
			{
				value = Consume(LexerTokenType::String).mToken;
			}

			viewChilds->props[key] = value;

			if (Check(LexerTokenType::Comma))
				Consume(LexerTokenType::Comma);
		}

		Consume(LexerTokenType::RightParen);
	}

	Consume(LexerTokenType::LeftBrace);

	while (!Check(LexerTokenType::RightBrace))
	{
		if (Check(LexerTokenType::Section)) // @if
		{
			if (GetCurrentToken().mToken == "if")
				viewChilds->childrens.push_back(ParseIfSection());
			else if(GetCurrentToken().mToken == "for")
				viewChilds->childrens.push_back(ParseForSection());

			continue;
		}
		else if (Check(LexerTokenType::Identifier))
		{
			viewChilds->childrens.push_back(ParseChildrens());
			continue;
		}
		else if (Check(LexerTokenType::String))
		{
			auto stringNode = new ASTViewNode();
			stringNode->nodeType = ASTViewNodeType::String;

			stringNode->tag = Consume(LexerTokenType::String).mToken;

			viewChilds->childrens.push_back(stringNode);

			continue;
		}
		else if (Check(LexerTokenType::LeftBrace))
		{
			Consume(LexerTokenType::LeftBrace);

			auto bindingNode = new ASTViewNode();
			bindingNode->nodeType = ASTViewNodeType::Binding;

			bindingNode->tag = Consume(LexerTokenType::Identifier).mToken;

			Consume(LexerTokenType::RightBrace);

			viewChilds->childrens.push_back(bindingNode);
			continue;
		}

		Advance();
	}

	Consume(LexerTokenType::RightBrace);

	return viewChilds;
}

/// <summary>
/// Parse if section
/// </summary>
/// <returns></returns>
ASTViewNode* Parser::ParseIfSection()
{
	//Consume(LexerTokenType::Section); // @
	Consume(LexerTokenType::Section); // if

	auto ifNode = new ASTViewNode();
	ifNode->nodeType = ASTViewNodeType::If;

	Consume(LexerTokenType::LeftParen);

	ifNode->condition = Consume(LexerTokenType::Identifier).mToken;

	// Skip == true/false
	while (!Check(LexerTokenType::RightParen))
		Advance();

	Consume(LexerTokenType::RightParen);

	Consume(LexerTokenType::LeftBrace);

	while (!Check(LexerTokenType::RightBrace))
	{
		if (Check(LexerTokenType::Identifier))
			ifNode->childrens.push_back(ParseChildrens());
		else if (Check(LexerTokenType::Section))
		{
			if (GetCurrentToken().mToken == "for")
				ifNode->childrens.push_back(ParseForSection());
			else if (GetCurrentToken().mToken == "if")
				ifNode->childrens.push_back(ParseIfSection());
		}
		else
			Advance();
	}
	Consume(LexerTokenType::RightBrace);

	return ifNode;
}

/// <summary>
/// Parse for section
/// </summary>
/// <returns></returns>
ASTViewNode* Parser::ParseForSection()
{
	Consume(LexerTokenType::Section); // for

	auto forNode = new ASTViewNode();
	forNode->nodeType = ASTViewNodeType::For;

	Consume(LexerTokenType::LeftParen);

	forNode->item = Consume(LexerTokenType::Identifier).mToken; // item
	Consume(LexerTokenType::Identifier); // from — пропускаем
	forNode->list = Consume(LexerTokenType::Identifier).mToken; // items

	Consume(LexerTokenType::RightParen);

	Consume(LexerTokenType::LeftBrace);
	while (!Check(LexerTokenType::RightBrace))
	{
		if (Check(LexerTokenType::Identifier))
			forNode->childrens.push_back(ParseChildrens());
		else if (Check(LexerTokenType::Section))
			forNode->childrens.push_back(ParseIfSection());
		else
			Advance();
	}
	Consume(LexerTokenType::RightBrace);

	return forNode;
}
