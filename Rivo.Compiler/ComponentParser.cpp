/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	ComponentParser.cpp
 * Date		Created: 20.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Parser for @component section
 *****************************************************************************/

#include "ComponentParser.h"

ComponentParser::ComponentParser()
{

}

ComponentParser::~ComponentParser()
{

}

/// <summary>
/// Parse @component section
/// </summary>
/// <param name="ctx"></param>
/// <returns></returns>
ASTComponent* ComponentParser::Parse(ParserContext& ctx)
{
	auto component = new ASTComponent();

	// Eat (
	ctx.Consume(LexerTokenType::LeftParen);

	// Get component name
	auto name = ctx.Consume(LexerTokenType::String).mToken;

	// Eat )
	ctx.Consume(LexerTokenType::RightParen);
	ctx.Consume(LexerTokenType::LeftBrace);

	component->mComponentName = name;

	// Get section name

	while (!ctx.Check(LexerTokenType::RightBrace))
	{
		auto secName = ctx.Consume(LexerTokenType::Section).mToken;
		if (secName == "props")
			component->mProps = ParsePropsSection(ctx);
		else if (secName == "static")
			component->mConstants = ParseConstantsSection(ctx);
		else if (secName == "script")
			component->mScriptNode = mScriptParser.Parse(ctx);
		else if (secName == "view")
			component->mViewState = mViewParser.Parse(ctx);
		else
			ctx.Advance();
	}

	return component;
}

/// <summary>
/// Parse @props section
/// </summary>
/// <param name="ctx"></param>
/// <returns></returns>
ASTComponentProps* ComponentParser::ParsePropsSection(ParserContext& ctx)
{
	auto props = new ASTComponentProps();

	// Check alias
	if (ctx.PredictType() == LexerTokenType::Identifier)
	{
		// Get alias for this section
		if (ctx.Consume(LexerTokenType::Identifier).mToken != "as")
		{
			return nullptr;
		}

		props->mAliasName = ctx.Consume(LexerTokenType::Identifier).mToken;
	}

	// eat {
	ctx.Consume(LexerTokenType::LeftBrace);

	while (!ctx.Check(LexerTokenType::RightBrace))
	{
		// Get key name
		auto keyName = ctx.Consume(LexerTokenType::Identifier).mToken;

		// Skip :
		ctx.Consume(LexerTokenType::Colon);

		ASTComponentProp prop = {};


		if (ctx.PredictType() == LexerTokenType::String)
		{
			prop.propValue = ctx.Consume(LexerTokenType::String).mToken;
			prop.type = ASTComponentProp::PropType::String;
		}
		else if (ctx.PredictType() == LexerTokenType::LeftBracket) // array
		{
			ctx.Consume(LexerTokenType::LeftBracket);
			prop.arrayElement = {
				{ASTComponentProp::PropType::String, "Sergey", {}},
				{ASTComponentProp::PropType::String, "Oleg", {}},
				{ASTComponentProp::PropType::String, "Igor", {}},
			};
			ctx.Consume(LexerTokenType::RightBracket);
			prop.type = ASTComponentProp::PropType::Array;
		}
		else
		{
			prop.propValue = ctx.Consume(LexerTokenType::Number).mToken;
			prop.type = ASTComponentProp::PropType::Number;
		}

		auto it = props->mProps.find(keyName);
		if (it != props->mProps.end())
		{
			// Send exception because key for prop is repeated!
			//continue;
		}
		else
		{
			props->mProps[keyName] = prop;
		}


		// Skip , after prop 
		if (ctx.Check(LexerTokenType::Comma))
			ctx.Consume(LexerTokenType::Comma);

	}

	// eat }
	ctx.Consume(LexerTokenType::RightBrace);

	return props;
}

/// <summary>
/// Parse @constants section
/// </summary>
/// <param name="ctx"></param>
/// <returns></returns>
ASTComponentConstants* ComponentParser::ParseConstantsSection(ParserContext& ctx)
{
	auto constants = new ASTComponentConstants();

	// eat {
	ctx.Consume(LexerTokenType::LeftBrace);

	while (!ctx.Check(LexerTokenType::RightBrace))
	{
		// Get constant name
		auto keyName = ctx.Consume(LexerTokenType::Identifier).mToken;

		// Skip :
		ctx.Consume(LexerTokenType::Colon);

		std::string keyValue;
		if (ctx.PredictType() == LexerTokenType::String)
			keyValue = ctx.Consume(LexerTokenType::String).mToken;
		else
			keyValue = ctx.Consume(LexerTokenType::Number).mToken;

		// Skip , after prop 
		if (ctx.Check(LexerTokenType::Comma))
			ctx.Consume(LexerTokenType::Comma);

		auto it = constants->mConstants.find(keyName);
		if (it != constants->mConstants.end())
		{
			// Send exception because key for constant is repeated!
			//continue;
		}
		else
		{
			constants->mConstants[keyName] = keyValue;
		}
	}

	// eat }
	ctx.Consume(LexerTokenType::RightBrace);

	return constants;
}
