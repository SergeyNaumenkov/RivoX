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

#include <exception>
#include <string>

class ParserException : public std::exception
{
public:
	ParserException(std::string message, int line, int column)
	{
		mMessage = message;
		mLine = line;
		mColumn = column;

		mMessage = "Parse error at line " + std::to_string(line) + ", column " + std::to_string(column) + ": " + message;
	}

	const char* what() const noexcept override { return mMessage.c_str(); }

	const std::string& GetExceptionMessage() const
	{
		return mMessage;
	}

	~ParserException()
	{

	}

private:
	std::string mMessage;
	int mLine;
	int mColumn;
};