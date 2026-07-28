/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	ExpressionSerializer.cpp
 * Date		Created: 23.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Serialize data from ASTExpression struct and convert to js data type
 *****************************************************************************/

#include "ExpressionSerializer.h"

std::string EscapeJsString2(const std::string& raw)
{
	std::string result;
	result.reserve(raw.size());
	for (char c : raw)
	{
		switch (c)
		{
		case '\n':
			result += "\\n";
			break;
		case '\r':
			result += "\\r";
			break;
		case '\t':
			result += "\\t";
			break;
		case '"':
			result += "\\\"";
			break;
		case '\\':
			result += "\\\\";
			break;
		case '\'':
			result += "\\'";
			break;
		default: result += c;
		}
	}
	return result;
}

// Serialize ASTExpression data
// Convert to JavaScript data type
std::string Rivox::Expression::Serialize(const ASTExpression& expr)
{
	switch (expr.type)
	{
	case ASTExpressionType::Identifier:
	case ASTExpressionType::Number:
	case ASTExpressionType::Boolean:
		return expr.value;

	case ASTExpressionType::MemberAccess:
		return Rivox::Expression::Serialize(*expr.object) + "." + expr.property;

	case ASTExpressionType::String:
		return "\'" + EscapeJsString2(expr.value) + "\'";

	case ASTExpressionType::Array:
	{
		std::string result = "[";
		for (int i = 0; i < expr.arrayElements.size(); i++)
		{
			i > 0 ? result += "," : "";

			auto arrItem = expr.arrayElements[i];
			result += Rivox::Expression::Serialize(arrItem);
		}
		result += "]";
		return result;
	}

	case ASTExpressionType::Object:
	{
		std::string result = "{";
		for (size_t i = 0; i < expr.objectEntries.size(); ++i)
		{
			result += expr.objectEntries[i].first + ": " + Serialize(expr.objectEntries[i].second);
			if (i + 1 < expr.objectEntries.size()) result += ", ";
		}
		result += "}";
		return result;
	}

	default:
		break;
	}
}

/// <summary>
/// Parse expression from ParserContext
/// </summary>
/// <param name="ctx"></param>
/// <returns></returns>
ASTExpression Rivox::Expression::ParseExpression(ParserContext& ctx)
{
	auto expr = ParsePrimaryExpression(ctx);

	// if next token after list name is dot - parse expression
	while (ctx.PredictType() == LexerTokenType::Dot)
	{
		ctx.Consume(LexerTokenType::Dot);
		std::string member = ctx.Consume(LexerTokenType::Identifier).mToken;

		ASTExpression memberExpr;
		memberExpr.type = ASTExpressionType::MemberAccess;
		memberExpr.object = new ASTExpression(std::move(expr));
		memberExpr.property = member;

		expr = std::move(memberExpr);
	}

	return expr;
}

// Parse token from ParserContext.
// Helper function for @ParseExpression
ASTExpression Rivox::Expression::ParsePrimaryExpression(ParserContext& ctx)
{
	// Get String
	if (ctx.PredictType() == LexerTokenType::String)
		return {
		.type = ASTExpressionType::String,
		.value = ctx.Consume(LexerTokenType::String).mToken
	};

	// Identifier
	if (ctx.PredictType() == LexerTokenType::Identifier)
		return {
		.type = ASTExpressionType::Identifier,
		.value = ctx.Consume(LexerTokenType::Identifier).mToken
	};

	// @bool | true or false
	if (ctx.PredictType() == LexerTokenType::Boolean)
		return {
		.type = ASTExpressionType::Boolean,
		.value = ctx.Consume(LexerTokenType::Boolean).mToken
	};

	// @number | 1234 or 1.1231234
	if (ctx.PredictType() == LexerTokenType::Number)
		return {
		.type = ASTExpressionType::Number,
		.value = ctx.Consume(LexerTokenType::Number).mToken
	};

	// @Array | [ smthg ]
	if (ctx.PredictType() == LexerTokenType::LeftBracket) {
		ctx.Consume(LexerTokenType::LeftBracket);

		ASTExpression arr = {};
		arr.type = ASTExpressionType::Array;

		while (ctx.PredictType() != LexerTokenType::RightBracket)
		{
			arr.arrayElements.push_back(ParseExpression(ctx));
			if (ctx.PredictType() == LexerTokenType::Comma)
				ctx.Consume(LexerTokenType::Comma);
		}

		ctx.Consume(LexerTokenType::RightBracket);

		return arr;
	}

	// @Object | { smthg }
	if (ctx.PredictType() == LexerTokenType::LeftBrace)
	{
		ctx.Consume(LexerTokenType::LeftBrace);

		ASTExpression obj = {};
		obj.type = ASTExpressionType::Object;

		while (ctx.PredictType() != LexerTokenType::RightBrace)
		{
			// get object key name
			std::string key = ctx.Consume(LexerTokenType::Identifier).mToken;
			ctx.Consume(LexerTokenType::Colon);

			// get value
			ASTExpression value = ParseExpression(ctx);

			obj.objectEntries.push_back({ key, value });

			if (ctx.PredictType() == LexerTokenType::Comma)
				ctx.Consume(LexerTokenType::Comma);
		}

		ctx.Consume(LexerTokenType::RightBrace);

		return obj;
	}

	return {};
}
