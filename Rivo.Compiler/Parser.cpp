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

	//DebugPrintAST(rootNode);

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
/// Parse Include Section
/// </summary>
/// <returns></returns>
ASTIncludesNode* Parser::ParseIncludeSection()
{
	Consume(LexerTokenType::LeftBrace);
	ASTIncludesNode* node = new ASTIncludesNode();

	while (!Check(LexerTokenType::RightBrace))
	{
		while (!Check(LexerTokenType::LeftParen))
			Advance();

		Consume(LexerTokenType::LeftParen);

		// include path
		auto includePath = Consume(LexerTokenType::String).mToken;

		ASTIncludeNode incNode = {};

		auto moveTo = includePath.find_last_of(".");
		auto ext = includePath.substr(moveTo + 1);

		if (moveTo == std::string::npos)
		{
			incNode.type = ASTIncludeType::Unknown;
		}
		else
		{
			if (ext == "rvx")
			{
				incNode.type = ASTIncludeType::Component;
			}
			else if (ext == "css")
			{
				incNode.type = ASTIncludeType::StyleSheet;
			}
			else if (ext == "js")
			{
				incNode.type = ASTIncludeType::Script;
			}
			else
			{
				incNode.type = ASTIncludeType::Unknown;
			}
		}

		incNode.path = includePath;
		node->includes.push_back(incNode);

		Consume(LexerTokenType::RightParen); // )
		Consume(LexerTokenType::Semicolon); // ;	
	}

	for (auto& inc : node->includes)
	{
		Debug::PrintMessage("Include Path Detect: '{}'", inc.path);
	}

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

	// arguments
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
			else if (Check(LexerTokenType::LeftBrace))
			{
				Consume(LexerTokenType::LeftBrace);

				std::string key2 = Consume(LexerTokenType::Identifier).mToken;
				while (Check(LexerTokenType::Dot))
				{
					Consume(LexerTokenType::Dot);
					key2 += ".";
					key2 += Consume(LexerTokenType::Identifier).mToken;
				}

				Consume(LexerTokenType::RightBrace);

				value = "{" + key2 + "}"; // помечаем как ссылку на binding, чтобы распознать в генераторе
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
			else if (GetCurrentToken().mToken == "for")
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
		else if (Check(LexerTokenType::LeftBrace)) // Binding
		{
			Consume(LexerTokenType::LeftBrace);

			auto bindingNode = new ASTViewNode();
			bindingNode->nodeType = ASTViewNodeType::Binding;

			std::string key = Consume(LexerTokenType::Identifier).mToken; // "props"

			// собираем полный путь, если есть точки: props.text -> "props.text"
			while (Check(LexerTokenType::Dot))
			{
				Consume(LexerTokenType::Dot);
				key += ".";
				key += Consume(LexerTokenType::Identifier).mToken;
			}

			bindingNode->tag = key;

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
