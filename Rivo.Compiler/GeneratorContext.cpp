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

GeneratorContext::GeneratorContext(ASTComponent* component, RootNode* root)
{
	mCurrentComponentNode = component;
	mRootNode = root;
}

GeneratorContext::~GeneratorContext()
{
}

ASTComponent* GeneratorContext::GetCurrentComponent()
{
	return mCurrentComponentNode;
}

void GeneratorContext::AddLocalBinding(std::string binding)
{
	mLocalBindings.push_back(binding);
}

std::vector<std::string> GeneratorContext::GetLocalBindings()
{
	return mLocalBindings;
}

int GeneratorContext::GetLocalBindingsCount()
{
	return mLocalBindings.size();
}

void GeneratorContext::ClearAllLocalBindings()
{
	mLocalBindings.clear();
}

// Get local variables
LocalVariableScope* GeneratorContext::GetLocalVariableScope()
{
	return mRootNode->mLocalScopeVariables;
}

/// <summary>
/// try get value from @static section
/// </summary>
/// <param name="keyName"></param>
/// <returns></returns>
std::optional<ASTExpression> GeneratorContext::ResolveStaticVariable(std::string keyName)
{
	if (!mCurrentComponentNode)
		return std::nullopt;

	if (mCurrentComponentNode->mScope.mStaticVars.empty())
		return std::nullopt;

	auto it = mCurrentComponentNode->mScope.mStaticVars.find(keyName);
	if (it == mCurrentComponentNode->mScope.mStaticVars.end())
		return std::nullopt;

	return it->second.expression;
}
