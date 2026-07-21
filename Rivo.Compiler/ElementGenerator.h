/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	ElementGenerator.h
 * Date		Created: 21.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Generator for dom elements via rivox 'h' function
 *****************************************************************************/

#pragma once

#include <string>
#include <functional>

#include "ASTNodes.h"

 // include js code writer
#include "JSCodeWriter.h"

class ElementGenerator
{
public:
	ElementGenerator();
	~ElementGenerator();

	// Generate element call string
	std::string GenerateElementCall(ASTViewNode* astViewNode, ASTComponent* currentComponent, std::function<std::string(ASTViewNode*, ASTComponent*)> recursiveParseViewNode);

private:
	void WriteElementProps(ASTViewElementProp& prop, JSCodeWriter& writer, ASTComponent* currentComponent);

};