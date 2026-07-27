/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	ComponentGenerator.h
 * Date		Created: 21.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Generator for components
 *****************************************************************************/

#pragma once

#include <string>
#include <functional>

#include "ASTNodes.h"

 // include js code writer
#include "JSCodeWriter.h"

#include "GeneratorContext.h"

class ComponentGenerator
{
public:
	ComponentGenerator();
	~ComponentGenerator();

	// Generate component for insert in vnode
	std::string GenerateComponentCall(ASTViewNode* astViewNode, GeneratorContext& ctx);

	// Generate component function for insert in javascript index file
	std::string GenerateComponentFunction(std::function<std::string(ASTViewNode*, GeneratorContext&)> recursiveParseViewNode, std::string componentName, GeneratorContext& ctx);

private:
	void WriteComponentCallProps(ASTViewElementProp& prop, JSCodeWriter& writer, GeneratorContext& ctx);
};