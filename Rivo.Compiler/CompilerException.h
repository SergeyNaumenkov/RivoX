/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	CompilerException.h
 * Date		Created: 10.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Base exception class for all compiler exceptions
 *****************************************************************************/

#pragma once

#include <exception>
#include <string>

class CompilerException : public std::exception
{
public:

	CompilerException(const std::string& message)
		: mMessage(message)
	{
	}

	const char* what() const noexcept override
	{
		return mMessage.c_str();
	}

	const std::string& GetExceptionMessage() const
	{
		return mMessage;
	}

	virtual ~CompilerException() noexcept = default;

protected:

	std::string mMessage;
};