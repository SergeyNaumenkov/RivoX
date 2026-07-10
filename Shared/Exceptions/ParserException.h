/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	ParserException.h
 * Date		Created: 06.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Exception class for Parser
 *****************************************************************************/

#pragma once

#include "CompilerException.h"


class ParserException : public CompilerException
{
public:

	ParserException(const std::string& message, int line, int column)
		:
		CompilerException(
			"Parse error at line "
			+ std::to_string(line)
			+ ", column "
			+ std::to_string(column)
			+ ": "
			+ message
		),

		mLine(line),
		mColumn(column)
	{

	}

	int GetLine() const
	{
		return mLine;
	}

	int GetColumn() const
	{
		return mColumn;
	}

private:

	int mLine;
	int mColumn;
};