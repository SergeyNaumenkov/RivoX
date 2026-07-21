/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	JSCodeWriter.h
 * Date		Created: 21.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Special class for writing java script code, with formatting
 *****************************************************************************/

#pragma once

#include <string>
#include <vector>
#include <functional>

class JSCodeWriter
{
public:
	JSCodeWriter();
	~JSCodeWriter();

	// Write JS function
	JSCodeWriter& WriteFunction(std::string funcTemplate);

	// Write JS expression
	JSCodeWriter& WriteCallExpression(std::string expr);

	// Write JS arguments
	JSCodeWriter& WriteArguments(std::string argument);

	// Write arrow
	JSCodeWriter& WriteArrow(std::vector<std::string> args, std::function<void()> body);

	// Write raw
	JSCodeWriter& WriteRaw(std::string rawString);

	// Write item
	template<typename Container>
	JSCodeWriter& WriteItems(const Container& container)
	{
		bool first = true;
		for (auto& item : container)
		{
			if (!first)
				mJSString += ",";

			mJSString += item;

			first = false;
		}

		return *this;
	}

	template<typename Item>
	JSCodeWriter& WriteItem(const Item& item)
	{
		if (GetCurrentContext().hasItems)
			mJSString += ",";

		mJSString += item;

		GetCurrentContext().hasItems = true;

		return *this;
	}

	JSCodeWriter& BeginArray();
	JSCodeWriter& EndArray();

	// Write Array
	JSCodeWriter& WriteArray(std::function<void()> body);

	// End call expression
	JSCodeWriter& WriteEndCallExpression();

	// Get String
	std::string GetString();

	void Reset();

private:
	struct Context {
		bool hasItems = false;
	};
	std::vector<Context> mContextStack;
	Context& GetCurrentContext() { return mContextStack.back(); }

	std::string mJSString;
};