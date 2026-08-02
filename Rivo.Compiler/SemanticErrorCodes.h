/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	SemanticErrorCodes.h
 * Date		Created: 10.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Error codes for semantic 
 *****************************************************************************/

#pragma once



namespace RivoX::Diagnostics
{
	enum class SemanticErrorCode
	{
		VoidTagContainsChildren = 300,
		ComponentWasNotFound = 301
	};

	inline std::string ConvertSemanticCodeToString(SemanticErrorCode code)
	{
		switch (code)
		{
		case RivoX::Diagnostics::SemanticErrorCode::VoidTagContainsChildren:
			return "300";
		case RivoX::Diagnostics::SemanticErrorCode::ComponentWasNotFound:
			return "301";
		default:
			return "unknown!";
		}
	}
}