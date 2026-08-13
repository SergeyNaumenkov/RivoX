/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	GeneratorContext.h
 * Date		Created: 22.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Shared manager for all contexts of JavaScript generator
 *****************************************************************************/

#pragma once

#include <string>
#include <optional>
#include "ASTNodes.h"

struct ContextLocalBindings
{
	std::string bindingName;
};

class GeneratorContext
{
public:
	GeneratorContext(ASTComponent* component, RootNode* root);
	~GeneratorContext();

	ASTComponent* GetCurrentComponent();

	void AddLocalBinding(std::string binding);
	std::vector <std::string> GetLocalBindings();
	int GetLocalBindingsCount();
	void ClearAllLocalBindings();

	// Get local variables
	LocalVariableScope* GetLocalVariableScope();

	// try get value from @static section
	std::optional<ASTExpression> ResolveStaticVariable(std::string keyName);

private:
	std::vector<std::string> mLocalBindings;
	ASTComponent* mCurrentComponentNode;

	RootNode* mRootNode;
};