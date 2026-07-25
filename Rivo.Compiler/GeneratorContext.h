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

class GeneratorContext
{
public:
	GeneratorContext(ASTComponent* component);
	~GeneratorContext();

	ASTComponent* GetCurrentComponent();

	// try get value from @static section
	std::optional<ASTExpression> ResolveStaticVariable(std::string keyName);

private:
	ASTComponent* mCurrentComponentNode;
};