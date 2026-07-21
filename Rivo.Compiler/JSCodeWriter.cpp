/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	JSCodeWriter.cpp
 * Date		Created: 21.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Special class for writing java script code, with formatting
 *****************************************************************************/

#include "JSCodeWriter.h"

JSCodeWriter::JSCodeWriter()
{
	mJSString = "";
}

JSCodeWriter::~JSCodeWriter()
{

}

/// <summary>
/// Write JS function
/// </summary>
/// <param name="funcTemplate"></param>
/// <returns></returns>
JSCodeWriter& JSCodeWriter::WriteFunction(std::string funcTemplate)
{
	mJSString += "function ";

	return *this;
}

/// <summary>
/// Write JS expression
/// </summary>
/// <param name="expr"></param>
/// <returns></returns>
JSCodeWriter& JSCodeWriter::WriteCallExpression(std::string expr)
{
	mJSString += expr + "(";
	return *this;
}

/// <summary>
/// Write JS arguments
/// </summary>
/// <returns></returns>
JSCodeWriter& JSCodeWriter::WriteArguments(std::string argument)
{
	mJSString += argument + ",";

	return *this;
}

JSCodeWriter& JSCodeWriter::WriteArrow(std::vector<std::string> args, std::function<void()> body)
{
	mJSString += "(";
	for (int i = 0; i < args.size(); i++)
	{
		if (i > 0)
			mJSString += ",";

		mJSString += args[i];
	}

	mJSString += ") =>";

	body();

	return *this;
}

/// <summary>
/// Write raw
/// </summary>
/// <param name="rawString"></param>
/// <returns></returns>
JSCodeWriter& JSCodeWriter::WriteRaw(std::string rawString)
{
	mJSString += rawString;
	return *this;
}

JSCodeWriter& JSCodeWriter::BeginArray()
{
	mContextStack.push_back(Context({}));
	mJSString += "[";
	return *this;
}

JSCodeWriter& JSCodeWriter::EndArray()
{
	mContextStack.pop_back();
	mJSString += "]";
	return *this;
}

/// <summary>
/// Write Array
/// </summary>
/// <param name="array"></param>
/// <returns></returns>
JSCodeWriter& JSCodeWriter::WriteArray(std::function<void()> body)
{
	mJSString += "[";
	body();
	mJSString += "]";

	return *this;
}

/// <summary>
/// End call expression
/// </summary>
/// <returns></returns>
JSCodeWriter& JSCodeWriter::WriteEndCallExpression()
{
	mJSString += ")";
	return *this;
}

/// <summary>
/// Get String
/// </summary>
/// <returns></returns>
std::string JSCodeWriter::GetString()
{
	return mJSString;
}

void JSCodeWriter::Reset()
{
	mJSString = "";
}


