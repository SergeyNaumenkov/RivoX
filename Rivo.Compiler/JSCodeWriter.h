#pragma once

#include "Core/Debug.h"

#include <string>
#include <vector>
#include <functional>

enum class JSOperators
{
	Equal
};

class JSCodeWriter
{
public:
	JSCodeWriter();
	~JSCodeWriter();

	// --- Structure ---
	JSCodeWriter& WriteFunction(std::string funcName, std::vector<std::string> args, std::function<void()> body);
	JSCodeWriter& WriteArrow(std::vector<std::string> args, std::function<void()> body);

	JSCodeWriter& WriteReturn(std::function<void()> body);
	JSCodeWriter& WriteReturnObject(std::function<void()> body);

	JSCodeWriter& WriteAssignment(std::string target, std::function<void()> value);
	JSCodeWriter& WriteVariable(std::string varType, std::string varName, std::function<void()> value);

	// --- Objects / Arrays ---
	JSCodeWriter& WriteObject(std::function<void()> body);
	JSCodeWriter& WriteArray(std::function<void()> body);

	// Comma-aware entries — all share the same context-stack comma logic
	JSCodeWriter& WriteProperty(std::string key);          // inside object: key: <value written next>
	JSCodeWriter& WriteMethod(std::string name, std::function<void()> body); // inside object: name() { body }
	JSCodeWriter& WriteSpread(std::string expr);            // ...expr
	JSCodeWriter& WriteItem(std::string item);               // raw array/arg item
	JSCodeWriter& WriteItem(std::function<void()> body);               // raw array/arg item

	template<typename Container, typename Fn>
	JSCodeWriter& WriteItems(const Container& container, Fn&& fn)
	{
		for (auto& item : container)
			WriteItem(fn(item));
		return *this;
	}

	// --- Calls ---
	JSCodeWriter& WriteCallExpression(std::string callee);
	JSCodeWriter& WriteArguments(std::vector<std::string> args); // writes each via WriteItem (comma-aware)
	JSCodeWriter& WriteEndCallExpression();

	// --- Literals / raw ---
	JSCodeWriter& WriteString(std::string value);
	JSCodeWriter& WriteNumber(std::string value);
	JSCodeWriter& WriteRaw(std::string value);
	JSCodeWriter& WriteOperator(JSOperators op);

	std::string GetString() const;
	void Reset();

private:
	struct Context { bool hasItems = false; };

	void PushContext();
	void PopContext();
	Context& CurrentContext();
	void WriteCommaIfNeeded();

	std::vector<Context> mContextStack;
	std::string mJSString;
};