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

namespace
{
	// Таблица приоритетов — чем выше число, тем крепче связывает.
	// 0 значит "это вообще не бинарный оператор", используется как
	// стоп-сигнал в ParseBinaryExpression.
	int GetBinaryPrecedence(LexerTokenType type)
	{
		switch (type)
		{
		case LexerTokenType::LooseEqual:
			return 14;
		case LexerTokenType::StrictEqual:
			return 13;
		default:                                    return 0;
		}
	}

	std::string BinaryOperatorToString(LexerTokenType type)
	{
		switch (type)
		{
		case LexerTokenType::LooseEqual:           return "==";
		case LexerTokenType::StrictEqual:          return "===";
		}
	}
}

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

	case ASTExpressionType::BinaryExpression:
		// Скобки вокруг каждой стороны — не самая компактная сериализация,
		// зато при любой вложенности (a == b && c == d) итоговый JS
		// гарантированно вычислится в том порядке, что и распарсился,
		// без необходимости знать приоритет операторов на этапе печати.
		return "(" + Rivox::Expression::Serialize(*expr.left)
			+ BinaryOperatorToString(expr.binaryOp)
			+ Rivox::Expression::Serialize(*expr.right) + ")";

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

	return {};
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

/// <summary>
/// Parses a primary expression, then any trailing member access (`.prop`)
/// chained onto it. This used to be the whole body of ParseExpression;
/// now it's the "leaf" that binary parsing bottoms out into.
/// </summary>
ASTExpression Rivox::Expression::ParseMemberExpression(ParserContext& ctx)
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

namespace
{
	/// <summary>
	/// Precedence-climbing binary expression parser. Parses a member
	/// expression, then greedily consumes any binary operator whose
	/// precedence is >= minPrecedence, recursing on the right-hand side
	/// with precedence + 1 to keep left-associativity for same-precedence
	/// chains (a == b == c reads as (a == b) == c, matching JS).
	/// </summary>
	ASTExpression ParseBinaryExpression(ParserContext& ctx, int minPrecedence)
	{
		ASTExpression left = Rivox::Expression::ParseMemberExpression(ctx);

		while (true)
		{
			LexerTokenType opType = ctx.PredictType();
			int precedence = GetBinaryPrecedence(opType);

			if (precedence == 0 || precedence < minPrecedence)
				break;

			ctx.Consume(opType);

			ASTExpression right = ParseBinaryExpression(ctx, precedence + 1);

			ASTExpression binary;
			binary.type = ASTExpressionType::BinaryExpression;
			binary.binaryOp = opType;
			binary.left = new ASTExpression(std::move(left));
			binary.right = new ASTExpression(std::move(right));

			left = std::move(binary);
		}

		return left;
	}
}

/// <summary>
/// Parse expression from ParserContext. Single public entry point —
/// handles member access (a.b.c) and any binary/comparison/logical
/// operator (==, ===, !=, !==, <, <=, >, >=, &&, ||) via precedence
/// climbing. Callers like @if no longer need their own operator-parsing
/// loop; they just call this once.
/// </summary>
/// <param name="ctx"></param>
/// <returns></returns>
ASTExpression Rivox::Expression::ParseExpression(ParserContext& ctx)
{
	return ParseBinaryExpression(ctx, 0);
}