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

#include "ExpressionSerializer.h"

// utils
#include "HtmlUtils.h"
#include <Exceptions/ParserException.h>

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
ASTViewNode* ViewParser::Parse(ParserContext& ctx, LocalVariableScope* localVarScope)
{
	mLocalScopeVariables = localVarScope;

	// Eat {
	ctx.Consume(LexerTokenType::LeftBrace);
	auto viewNode = new ASTViewElementNode();

	// It's plug
	viewNode->tag = "__root__";
	viewNode->nodeType = ASTViewNodeType::Element;

	while (!ctx.Check(LexerTokenType::RightBrace))
	{
		viewNode->children.push_back(ParseViewChildrens(ctx));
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
	auto viewChilds = new ASTViewElementNode();

	// Get tag name
	viewChilds->tag = ctx.Consume(LexerTokenType::Identifier).mToken;

	if (ctx.Check(LexerTokenType::Dot))
	{
		ctx.Consume(LexerTokenType::Dot).mToken;

		std::string r = viewChilds->tag + "." + ctx.Consume(LexerTokenType::Identifier).mToken;

		// Parse expresion
		auto exprNode = new ASTViewElementNode();
		exprNode->tag = r;
		exprNode->nodeType = ASTViewNodeType::Variable;
		return exprNode;
	}

	// Parse attributes
	ParseElementAttributes(ctx, viewChilds);

	// Eat {
	bool isInline = false;
	if (ctx.PredictType() != LexerTokenType::Semicolon)
		ctx.Consume(LexerTokenType::LeftBrace);
	else
	{
		ctx.Consume(LexerTokenType::Semicolon);
		isInline = true;
	}

	// Parse all
	if (RivoX::HtmlUtils::IsVoidTag(viewChilds->tag) && viewChilds->children.size() > 0)
	{
		Debug::PrintError("Void element '{}' cannot contain children!", viewChilds->tag);
		return nullptr;
	}
	ParseElementChildrens(ctx, viewChilds);

	// Eat }
	if (!isInline)
		ctx.Consume(LexerTokenType::RightBrace);

	return viewChilds;
}

/// <summary>
/// Parse attributes
/// </summary>
/// <param name="ctx"></param>
/// <param name="view"></param>
void ViewParser::ParseElementAttributes(ParserContext& ctx, ASTViewElementNode*& view)
{
	if (ctx.Check(LexerTokenType::LeftParen))
	{
		// Eat (
		ctx.Consume(LexerTokenType::LeftParen);

		ASTViewElementProp elementProp = {};

		// Parse until we won't get to ')'
		while (!ctx.Check(LexerTokenType::RightParen))
		{
			// If it spread just eat 
			if (ctx.PredictType() == LexerTokenType::Spread)
			{
				ctx.Consume(LexerTokenType::Spread).mToken;
				auto spreadValue = Rivox::Expression::ParseExpression(ctx);

				elementProp.value = spreadValue;
				elementProp.isSpread = true;
				view->props.push_back(elementProp);
			}
			else
			{
				// Get attribute key name
				auto key = ctx.Consume(LexerTokenType::Identifier).mToken;

				// Eat :
				ctx.Consume(LexerTokenType::Colon);

				std::string value;

				elementProp.key = key;
				elementProp.value = Rivox::Expression::ParseExpression(ctx);

				if (ctx.PredictType() == LexerTokenType::LeftParen)
				{
					ctx.Consume(LexerTokenType::LeftParen).mToken;
					elementProp.value.value += "(";

					while (!ctx.Check(LexerTokenType::RightParen))
					{
						auto c = Rivox::Expression::ParseExpression(ctx);
						elementProp.value.value += Rivox::Expression::Serialize(c);

						if (ctx.PredictType() == LexerTokenType::Comma)
						{
							ctx.Consume(LexerTokenType::Comma);
							elementProp.value.value += ",";
						}
					}
					elementProp.value.value += ")";

					ctx.Consume(LexerTokenType::RightParen).mToken;
				}

				view->props.push_back(elementProp);
			}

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
void ViewParser::ParseElementChildrens(ParserContext& ctx, ASTViewElementNode*& view)
{
	while (!ctx.Check(LexerTokenType::RightBrace))
	{
		if (ctx.Check(LexerTokenType::Section))
		{
			if (ctx.GetCurrentToken().mToken == "if")
				view->children.push_back(ParseIfSection(ctx));
			else if (ctx.GetCurrentToken().mToken == "for")
				view->children.push_back(ParseForSection(ctx));
			else if (ctx.GetCurrentToken().mToken == "component")
				view->children.push_back(ParseInlineComponent(ctx));

			continue;
		}
		else if (ctx.Check(LexerTokenType::Identifier))
		{
			auto identifier = ctx.PeekToken().mToken;
			if (std::isupper(identifier[0]))
			{
				if (identifier == "Rivox")
				{
					// Eat Rivox
					ctx.Consume(LexerTokenType::Identifier);

					// Eat dot
					ctx.Consume(LexerTokenType::Dot);

					// Eat Component
					ctx.Consume(LexerTokenType::Identifier);

					auto componentNode = new ASTViewElementNode();
					componentNode->nodeType = ASTViewNodeType::Component;

					// Eat (
					ctx.Consume(LexerTokenType::LeftParen);

					ASTViewElementProp props = {};
					while (!ctx.Check(LexerTokenType::RightParen))
					{
						// Get prop key name
						props.key = ctx.Consume(LexerTokenType::Identifier).mToken;

						// eat :
						ctx.Consume(LexerTokenType::Colon);

						// Get prop value
						props.value = Rivox::Expression::ParseExpression(ctx);

						if (ctx.Check(LexerTokenType::Comma))
							ctx.Consume(LexerTokenType::Comma);

						if (props.key == "is")
							componentNode->tag = props.value.value;
						else
							componentNode->props.push_back(props);
					}

					// Get reactivity var name

					// Eat )
					ctx.Consume(LexerTokenType::RightParen);

					// Eat ;
					ctx.Consume(LexerTokenType::Semicolon);

					if (ctx.PredictType() == LexerTokenType::LeftBrace)
					{
						ctx.Consume(LexerTokenType::LeftBrace);
						ctx.Consume(LexerTokenType::RightBrace);
					}

					view->children.push_back(componentNode);
					continue;
				}

				view->children.push_back(ParseInlineComponent(ctx));
				continue;
			}



			view->children.push_back(ParseViewChildrens(ctx));
			continue;
		}
		// Just string value
		else if (ctx.Check(LexerTokenType::String))
		{
			// Prepare node
			auto stringNode = new ASTViewElementNode();
			stringNode->nodeType = ASTViewNodeType::String;

			// Get tag name
			stringNode->tag = ctx.Consume(LexerTokenType::String).mToken;

			// Save it
			view->children.push_back(stringNode);
			continue;
		}
		// Binding
		else if (ctx.Check(LexerTokenType::LeftBrace))
		{
			// Eat {
			ctx.Consume(LexerTokenType::LeftBrace);

			// Prepare node
			auto bindingNode = new ASTViewElementNode();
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

			if (ctx.PredictType() == LexerTokenType::LeftParen)
			{
				ctx.Consume(LexerTokenType::LeftParen).mToken;
				bindingNode->tag += "(";

				while (!ctx.Check(LexerTokenType::RightParen))
				{
					auto c = Rivox::Expression::ParseExpression(ctx);
					bindingNode->tag += Rivox::Expression::Serialize(c);

					if (ctx.PredictType() == LexerTokenType::Comma)
					{
						ctx.Consume(LexerTokenType::Comma);
						bindingNode->tag += ",";
					}
				}
				bindingNode->tag += ")";

				ctx.Consume(LexerTokenType::RightParen).mToken;
			}

			// Eat }
			ctx.Consume(LexerTokenType::RightBrace);

			view->children.push_back(bindingNode);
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
ASTViewNode* ViewParser::ParseIfSection(ParserContext& ctx)
{
	const auto ifBlockNode = new ASTViewIfNode();
	ifBlockNode->nodeType = ASTViewNodeType::If;

	// Eat if
	ctx.Consume(LexerTokenType::Section);

	// Eat (
	ctx.Consume(LexerTokenType::LeftParen);

	// Get condition
	//ifBlockNode->condition = Rivox::Expression::ParseExpression(ctx);

	ifBlockNode->condition.value += "() => ";

	auto condition = Rivox::Expression::ParseExpression(ctx);
	ifBlockNode->condition.value += Rivox::Expression::Serialize(condition);

	ctx.Consume(LexerTokenType::RightParen).mToken;

	// Eat {
	ctx.Consume(LexerTokenType::LeftBrace);

	while (!ctx.Check(LexerTokenType::RightBrace))
	{
		// Check just identifier
		if (ctx.Check(LexerTokenType::Identifier))
			ifBlockNode->children.push_back(ParseViewChildrens(ctx));
		// Parse body if it have @for or @if section
		// Recursive
		else if (ctx.Check(LexerTokenType::Section))
		{
			if (ctx.GetCurrentToken().mToken == "for")
				ifBlockNode->children.push_back(ParseForSection(ctx));
			else if (ctx.GetCurrentToken().mToken == "if")
				ifBlockNode->children.push_back(ParseIfSection(ctx));
		}
		else
		{
			ctx.Advance();
		}
	}

	// Eat }
	ctx.Consume(LexerTokenType::RightBrace);

	// Check @else 
	if (ctx.PredictType() == LexerTokenType::Section) {
		Debug::PrintMessage("Parsing @else!");

		// Eat else
		ctx.Consume(LexerTokenType::Section);

		// Eat {
		ctx.Consume(LexerTokenType::LeftBrace);

		while (!ctx.Check(LexerTokenType::RightBrace))
		{
			// Check just identifier
			if (ctx.Check(LexerTokenType::Identifier))
				ifBlockNode->elseChildren.push_back(ParseViewChildrens(ctx));
			// Parse body if it have @for or @if section
			// Recursive
			else if (ctx.Check(LexerTokenType::Section))
			{
				if (ctx.GetCurrentToken().mToken == "for")
					ifBlockNode->elseChildren.push_back(ParseForSection(ctx));
				else if (ctx.GetCurrentToken().mToken == "if")
					ifBlockNode->elseChildren.push_back(ParseIfSection(ctx));
			}
			else
			{
				ctx.Advance();
			}
		}

		// Eat }
		ctx.Consume(LexerTokenType::RightBrace);
	}

	return ifBlockNode;
}

/// <summary>
/// Parse for section
/// </summary>
/// <param name="ctx"></param>
/// <param name="view"></param>
/// <returns></returns>
ASTViewNode* ViewParser::ParseForSection(ParserContext& ctx)
{
	const auto forBlockNode = new ASTViewForNode();
	forBlockNode->nodeType = ASTViewNodeType::For;

	// Eat for
	ctx.Consume(LexerTokenType::Section);

	// Eat (
	ctx.Consume(LexerTokenType::LeftParen);

	// Get item name
	forBlockNode->item = ctx.Consume(LexerTokenType::Identifier).mToken;

	// Skip 'from' word
	if (ctx.GetCurrentToken().mToken != "from")
	{
		LexerToken current = ctx.PeekToken();
		extern std::string TokenToString(LexerTokenType type);

		std::string TokenTypeToString(LexerTokenType tokenType);
		throw ParserException(
			"Expected '" + TokenTypeToString(LexerTokenType::Identifier) + "(from)' " + "but got '" + TokenTypeToString(current.mTokenType) + "' ('" + current.mToken + "')",
			current.mLine,
			current.mColumn
		);
	}
	ctx.Consume(LexerTokenType::Identifier);

	// Get list name 
	forBlockNode->list = Rivox::Expression::ParseExpression(ctx);

	// Eat )
	ctx.Consume(LexerTokenType::RightParen);

	// Parse
	ctx.Consume(LexerTokenType::LeftBrace);
	while (!ctx.Check(LexerTokenType::RightBrace))
	{
		// Parse element
		if (ctx.Check(LexerTokenType::Identifier))
		{
			forBlockNode->children.push_back(ParseViewChildrens(ctx));
		}
		// Expression
		else if (ctx.Check(LexerTokenType::LeftBrace))
		{
			ctx.Consume(LexerTokenType::LeftBrace);

			auto exprNode = new ASTViewElementNode();
			exprNode->nodeType = ASTViewNodeType::Variable;

			exprNode->tag = ctx.Consume(LexerTokenType::Identifier).mToken;

			ctx.Consume(LexerTokenType::RightBrace);

			forBlockNode->children.push_back(exprNode);
		}
		// Parse special sections. @if
		else if (ctx.Check(LexerTokenType::Section))
		{
			forBlockNode->children.push_back(ParseIfSection(ctx));
		}
		else if (ctx.Check(LexerTokenType::String))
		{
			auto exprNode = new ASTViewElementNode();
			exprNode->nodeType = ASTViewNodeType::String;

			exprNode->tag = ctx.Consume(LexerTokenType::String).mToken;

			forBlockNode->children.push_back(exprNode);
		}
		else
		{
			ctx.Advance();
		}
	}

	// Eat }
	ctx.Consume(LexerTokenType::RightBrace);

	return forBlockNode;
}

/// <summary>
/// Parse inline component
/// </summary>
/// <param name="ctx"></param>
/// <param name="view"></param>
/// <returns></returns>
ASTViewNode* ViewParser::ParseInlineComponent(ParserContext& ctx)
{
	auto componentNode = new ASTViewElementNode();
	componentNode->nodeType = ASTViewNodeType::Component;

	// Eat for
	//ctx.Consume(LexerTokenType::Section);

	// Get component name
	std::string componentName = "";

	if (ctx.PredictType() == LexerTokenType::Identifier)
	{
		componentNode->tag = ctx.Consume(LexerTokenType::Identifier).mToken;
		//componentNode->tagType = ASTViewElementTagType::Identifier;
	}
	else if (ctx.PredictType() == LexerTokenType::String)
	{
		componentNode->tag = ctx.Consume(LexerTokenType::String).mToken;
		//componentNode->tagType = ASTViewElementTagType::String;
	}

	// Eat (
	ctx.Consume(LexerTokenType::LeftParen);

	// Parse props for component
	ASTViewElementProp props = {};
	//if (ctx.Check(LexerTokenType::Comma))
	//{
		// eat ,
		//ctx.Consume(LexerTokenType::Comma);

	while (!ctx.Check(LexerTokenType::RightParen))
	{
		// Get prop key name
		props.key = ctx.Consume(LexerTokenType::Identifier).mToken;

		// eat :
		ctx.Consume(LexerTokenType::Colon);

		// Get prop value
		props.value = Rivox::Expression::ParseExpression(ctx);

		/*			// Get prop value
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
					}*/

		if (ctx.Check(LexerTokenType::Comma))
			ctx.Consume(LexerTokenType::Comma);

		componentNode->props.push_back(props);
	}
	//}

	// Eat )
	ctx.Consume(LexerTokenType::RightParen);

	// Eat ;
	ctx.Consume(LexerTokenType::Semicolon);

	if (ctx.PredictType() == LexerTokenType::LeftBrace)
	{
		ctx.Consume(LexerTokenType::LeftBrace);
		ctx.Consume(LexerTokenType::RightBrace);
	}

	return componentNode;
}
