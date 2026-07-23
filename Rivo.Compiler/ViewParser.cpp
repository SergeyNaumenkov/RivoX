/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	ViewParser.h
 * Date		Created: 06.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		View parser for AST Include Node
 *****************************************************************************/

#include "ViewParser.h"

 // Core
#include "Core/Debug.h"

// utils
#include "HtmlUtils.h"

ViewParser::ViewParser()
{
}

ViewParser::~ViewParser()
{
}

/// <summary>
/// Parse view section
/// </summary>
/// <param name="ctx"></param>
/// <returns></returns>
ASTViewNode* ViewParser::Parse(ParserContext& ctx)
{
	// Eat {
	ctx.Consume(LexerTokenType::LeftBrace);
	auto viewNode = new ASTViewNode();

	// It's plug
	viewNode->tag = "__root__";
	viewNode->nodeType = ASTViewNodeType::Element;

	while (!ctx.Check(LexerTokenType::RightBrace))
	{
		viewNode->childrens.push_back(ParseViewChildrens(ctx));
	}

	return viewNode;
}

/// <summary>
/// Parse childrens from view
/// </summary>
/// <param name="ctx"></param>
/// <returns></returns>
ASTViewNode* ViewParser::ParseViewChildrens(ParserContext& ctx)
{
	auto viewChilds = new ASTViewNode();

	// Get tag name
	viewChilds->tag = ctx.Consume(LexerTokenType::Identifier).mToken;

	if (ctx.Check(LexerTokenType::Dot))
	{
		ctx.Consume(LexerTokenType::Dot).mToken;

		std::string r = viewChilds->tag + "." + ctx.Consume(LexerTokenType::Identifier).mToken;

		// Parse expresion
		auto exprNode = new ASTViewNode();
		exprNode->tag = r;
		exprNode->nodeType = ASTViewNodeType::Variable;
		return exprNode;
	}

	// Parse attributes
	ParseElementAttributes(ctx, viewChilds);

	// Eat {
	ctx.Consume(LexerTokenType::LeftBrace);

	// Parse all
	if (RivoX::HtmlUtils::IsVoidTag(viewChilds->tag) && viewChilds->childrens.size() > 0)
	{
		Debug::PrintError("Void element '{}' cannot contain children!", viewChilds->tag);
		return nullptr;
	}
	ParseElementChildrens(ctx, viewChilds);

	// Eat }
	ctx.Consume(LexerTokenType::RightBrace);

	return viewChilds;
}

/// <summary>
/// Parse attributes
/// </summary>
/// <param name="ctx"></param>
/// <param name="view"></param>
void ViewParser::ParseElementAttributes(ParserContext& ctx, ASTViewNode*& view)
{
	if (ctx.Check(LexerTokenType::LeftParen))
	{
		// Eat (
		ctx.Consume(LexerTokenType::LeftParen);

		ASTViewElementProp elementProp = {};

		// Parse until we won't get to ')'
		while (!ctx.Check(LexerTokenType::RightParen))
		{
			// Get attribute key name
			auto key = ctx.Consume(LexerTokenType::Identifier).mToken;

			// Eat :
			ctx.Consume(LexerTokenType::Colon);

			std::string value;

			// if string value - just parse it
			if (ctx.Check(LexerTokenType::String))
			{
				elementProp.type = ASTViewElementPropType::String;
				elementProp.key = key;
				elementProp.value = ctx.Consume(LexerTokenType::String).mToken;
			}
			// if boolean value
			else if (ctx.Check(LexerTokenType::Boolean))
			{
				elementProp.type = ASTViewElementPropType::Boolean;
				elementProp.key = key;
				elementProp.value = ctx.Consume(LexerTokenType::Boolean).mToken;
			}
			// if Number value
			else if (ctx.Check(LexerTokenType::Number))
			{
				elementProp.type = ASTViewElementPropType::Number;
				elementProp.key = key;
				elementProp.value = ctx.Consume(LexerTokenType::Number).mToken;
			}
			else if (ctx.Check(LexerTokenType::Identifier))
			{
				elementProp.type = ASTViewElementPropType::Identifier;
				elementProp.key = key;

				std::string result;

				result += ctx.Consume(LexerTokenType::Identifier).mToken;

				while (ctx.Check(LexerTokenType::Dot))
				{
					ctx.Consume(LexerTokenType::Dot);

					result += ".";
					result += ctx.Consume(LexerTokenType::Identifier).mToken;
				}

				// Concat strings if in props def function
				if (ctx.PredictType() == LexerTokenType::LeftParen)
				{
					ctx.Consume(LexerTokenType::LeftParen);

					result += "(";
					while (!ctx.Check(LexerTokenType::RightParen))
					{
						result += ctx.Consume(LexerTokenType::Identifier).mToken;

						// Eat ,
						if (ctx.Check(LexerTokenType::Comma))
							ctx.Consume(LexerTokenType::Comma);
					}
					result += ")";
					ctx.Consume(LexerTokenType::RightParen);
				}

				elementProp.value = result;
			}
			// if binding - parse it :)
			else if (ctx.Check(LexerTokenType::LeftBrace))
			{
				ctx.Consume(LexerTokenType::LeftBrace);

				// Get binding var name
				std::string key2 = ctx.Consume(LexerTokenType::Identifier).mToken;

				// Concrate strings
				while (ctx.Check(LexerTokenType::Dot))
				{
					ctx.Consume(LexerTokenType::Dot);
					key2 += ".";
					key2 += ctx.Consume(LexerTokenType::Identifier).mToken;
				}

				// Eat }
				ctx.Consume(LexerTokenType::RightBrace);

				value = "{" + key2 + "}";
			}

			// Save it
			view->props.push_back(elementProp);

			// Eat ,
			if (ctx.Check(LexerTokenType::Comma))
				ctx.Consume(LexerTokenType::Comma);
		}

		ctx.Consume(LexerTokenType::RightParen);
	}
}

/// <summary>
/// Parse element childrens
/// </summary>
/// <param name="ctx"></param>
/// <param name="view"></param>
void ViewParser::ParseElementChildrens(ParserContext& ctx, ASTViewNode*& view)
{
	while (!ctx.Check(LexerTokenType::RightBrace))
	{
		if (ctx.Check(LexerTokenType::Section))
		{
			if (ctx.GetCurrentToken().mToken == "if")
				view->childrens.push_back(ParseIfSection(ctx, view));
			else if (ctx.GetCurrentToken().mToken == "for")
				view->childrens.push_back(ParseForSection(ctx, view));
			else if (ctx.GetCurrentToken().mToken == "component")
				view->childrens.push_back(ParseInlineComponent(ctx, view));

			continue;
		}
		else if (ctx.Check(LexerTokenType::Identifier))
		{
			view->childrens.push_back(ParseViewChildrens(ctx));
			continue;
		}
		// Just string value
		else if (ctx.Check(LexerTokenType::String))
		{
			// Prepare node
			auto stringNode = new ASTViewNode();
			stringNode->nodeType = ASTViewNodeType::String;

			// Get tag name
			stringNode->tag = ctx.Consume(LexerTokenType::String).mToken;

			// Save it
			view->childrens.push_back(stringNode);
			continue;
		}
		// Binding
		else if (ctx.Check(LexerTokenType::LeftBrace))
		{
			// Eat {
			ctx.Consume(LexerTokenType::LeftBrace);

			// Prepare node
			auto bindingNode = new ASTViewNode();
			bindingNode->nodeType = ASTViewNodeType::Binding;

			// Get binding key name
			std::string key = ctx.Consume(LexerTokenType::Identifier).mToken;

			// props.
			while (ctx.Check(LexerTokenType::Dot))
			{
				ctx.Consume(LexerTokenType::Dot);
				key += ".";
				key += ctx.Consume(LexerTokenType::Identifier).mToken;
			}

			// save binding tag name
			bindingNode->tag = key;

			// Eat }
			ctx.Consume(LexerTokenType::RightBrace);

			view->childrens.push_back(bindingNode);
			continue;
		}

		ctx.Advance();
	}
}

/// <summary>
/// Parse if section
/// </summary>
/// <param name="ctx"></param>
/// <param name="view"></param>
ASTViewNode* ViewParser::ParseIfSection(ParserContext& ctx, ASTViewNode*& view)
{
	// Eat if
	ctx.Consume(LexerTokenType::Section);

	auto ifNode = new ASTViewNode();
	ifNode->nodeType = ASTViewNodeType::If;

	// Eat (
	ctx.Consume(LexerTokenType::LeftParen);

	// Get condition
	ifNode->condition = ctx.Consume(LexerTokenType::Identifier).mToken;

	// Eat all until we won't get to ')'
	while (!ctx.Check(LexerTokenType::RightParen))
		ctx.Advance();

	// Eat )
	ctx.Consume(LexerTokenType::RightParen);

	// Eat {
	ctx.Consume(LexerTokenType::LeftBrace);

	while (!ctx.Check(LexerTokenType::RightBrace))
	{
		// Check just identifier
		if (ctx.Check(LexerTokenType::Identifier))
			ifNode->childrens.push_back(ParseViewChildrens(ctx));
		// Parse body if it have @for or @if section
		// Recursive
		else if (ctx.Check(LexerTokenType::Section))
		{
			if (ctx.GetCurrentToken().mToken == "for")
				ifNode->childrens.push_back(ParseForSection(ctx, view));
			else if (ctx.GetCurrentToken().mToken == "if")
				ifNode->childrens.push_back(ParseIfSection(ctx, view));
		}
		else
		{
			ctx.Advance();
		}
	}

	// Eat }
	ctx.Consume(LexerTokenType::RightBrace);

	return ifNode;
}

/// <summary>
/// Parse for section
/// </summary>
/// <param name="ctx"></param>
/// <param name="view"></param>
/// <returns></returns>
ASTViewNode* ViewParser::ParseForSection(ParserContext& ctx, ASTViewNode*& view)
{
	// Eat for
	ctx.Consume(LexerTokenType::Section);

	// Prepare node
	auto forNode = new ASTViewNode();
	forNode->nodeType = ASTViewNodeType::For;

	// Eat (
	ctx.Consume(LexerTokenType::LeftParen);

	// Get item name
	forNode->item = ctx.Consume(LexerTokenType::Identifier).mToken;

	// Skip 'from' word
	ctx.Consume(LexerTokenType::Identifier);

	// Get list name 
	forNode->list = ctx.Consume(LexerTokenType::Identifier).mToken;

	// if next token after list name is dot - parse expression
	if (ctx.PredictType() == LexerTokenType::Dot)
	{
		ctx.Consume(LexerTokenType::Dot);
		auto member = ctx.Consume(LexerTokenType::Identifier).mToken;

		forNode->list += "." + member;
	}

	// Eat )
	ctx.Consume(LexerTokenType::RightParen);

	// Parse
	ctx.Consume(LexerTokenType::LeftBrace);
	while (!ctx.Check(LexerTokenType::RightBrace))
	{
		// Parse element
		if (ctx.Check(LexerTokenType::Identifier))
		{
			forNode->childrens.push_back(ParseViewChildrens(ctx));
		}
		// Expression
		else if (ctx.Check(LexerTokenType::LeftBrace))
		{
			ctx.Consume(LexerTokenType::LeftBrace);

			auto exprNode = new ASTViewNode();
			exprNode->nodeType = ASTViewNodeType::Variable;

			exprNode->tag = ctx.Consume(LexerTokenType::Identifier).mToken;

			ctx.Consume(LexerTokenType::RightBrace);

			forNode->childrens.push_back(exprNode);
		}
		// Parse special sections. @if
		else if (ctx.Check(LexerTokenType::Section))
		{
			forNode->childrens.push_back(ParseIfSection(ctx, view));
		}
		else if (ctx.Check(LexerTokenType::String))
		{
			auto exprNode = new ASTViewNode();
			exprNode->nodeType = ASTViewNodeType::String;

			exprNode->tag = ctx.Consume(LexerTokenType::String).mToken;

			forNode->childrens.push_back(exprNode);
		}
		else
		{
			ctx.Advance();
		}
	}

	// Eat }
	ctx.Consume(LexerTokenType::RightBrace);

	return forNode;
}

/// <summary>
/// Parse inline component
/// </summary>
/// <param name="ctx"></param>
/// <param name="view"></param>
/// <returns></returns>
ASTViewNode* ViewParser::ParseInlineComponent(ParserContext& ctx, ASTViewNode*& view)
{
	auto componentNode = new ASTViewNode();
	componentNode->nodeType = ASTViewNodeType::Component;

	// Eat for
	ctx.Consume(LexerTokenType::Section);

	// Eat (
	ctx.Consume(LexerTokenType::LeftParen);

	// Get component name
	std::string componentName = "";

	if (ctx.PredictType() == LexerTokenType::Identifier)
	{
		componentNode->tag = ctx.Consume(LexerTokenType::Identifier).mToken;
		componentNode->tagType = ASTViewElementTagType::Identifier;
	}
	else if (ctx.PredictType() == LexerTokenType::String)
	{
		componentNode->tag = ctx.Consume(LexerTokenType::String).mToken;
		componentNode->tagType = ASTViewElementTagType::String;
	}

	// Parse props for component
	ASTViewElementProp props = {};
	if (ctx.Check(LexerTokenType::Comma))
	{
		// eat ,
		ctx.Consume(LexerTokenType::Comma);

		while (!ctx.Check(LexerTokenType::RightParen))
		{
			props.key = ctx.Consume(LexerTokenType::Identifier).mToken;

			// eat :
			ctx.Consume(LexerTokenType::Colon);

			// Get prop value
			if (ctx.PredictType() == LexerTokenType::String)
			{
				props.value = ctx.Consume(LexerTokenType::String).mToken;
				props.type = ASTViewElementPropType::String;
			}
			else if (ctx.PredictType() == LexerTokenType::LeftBracket) // array
			{
				ctx.Consume(LexerTokenType::LeftBracket);
				props.arrayElements = {
					{ASTViewElementPropType::String, "Sergey", {}},
					{ASTViewElementPropType::String, "Oleg", {}},
					{ASTViewElementPropType::String, "Igor", {}},
				};
				ctx.Consume(LexerTokenType::RightBracket);
				props.type = ASTViewElementPropType::Array;
			}
			else if (ctx.PredictType() == LexerTokenType::Identifier)
			{
				props.value = ctx.Consume(LexerTokenType::Identifier).mToken;
				props.type = ASTViewElementPropType::Identifier;
			}

			if (ctx.Check(LexerTokenType::Comma))
				ctx.Consume(LexerTokenType::Comma);

			componentNode->props.push_back(props);
		}
	}

	// Eat )
	ctx.Consume(LexerTokenType::RightParen);

	// Eat ;
	//ctx.Consume(LexerTokenType::Semicolon);

	ctx.Consume(LexerTokenType::LeftBrace);

	// Eat }
	ctx.Consume(LexerTokenType::RightBrace);

	return componentNode;
}
