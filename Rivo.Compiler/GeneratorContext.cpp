/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	GeneratorContext.cpp
 * Date		Created: 22.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Shared manager for all contexts of JavaScript generator
 *****************************************************************************/

#include "GeneratorContext.h"

GeneratorContext::GeneratorContext(ASTComponent* component)
{
	mCurrentComponentNode = component;
}

GeneratorContext::~GeneratorContext()
{
}

ASTComponent* GeneratorContext::GetCurrentComponent()
{
	return mCurrentComponentNode;
}

/// <summary>
/// try get value from @static section
/// </summary>
/// <param name="keyName"></param>
/// <returns></returns>
std::optional<std::string> GeneratorContext::ResolveStaticContants(std::string keyName)
{
	if (!mCurrentComponentNode)
		return std::nullopt;

	auto it = mCurrentComponentNode->mConstants->mConstants.find(keyName);
	if (it == mCurrentComponentNode->mConstants->mConstants.end())
		return std::nullopt;

	return it->second.value;
}
