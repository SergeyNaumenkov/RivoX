/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	SemanticException.h
 * Date		Created: 10.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Exception class for Semantic Analyzer
 *****************************************************************************/

#pragma once

#include "CompilerException.h"
#include "SemanticErrorCodes.h"

class SemanticException : public CompilerException
{
public:

	SemanticException(RivoX::Diagnostics::SemanticErrorCode code, const std::string& message)
		:
		CompilerException(
			"RVX" + RivoX::Diagnostics::ConvertSemanticCodeToString(code)
			+ ": " + message
		)
	{

	}

};