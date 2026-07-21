#include "JSCodeWriter.h"

JSCodeWriter::JSCodeWriter() {}
JSCodeWriter::~JSCodeWriter() {}

// ----------------- internal context helpers -----------------

void JSCodeWriter::PushContext()
{
	mContextStack.push_back(Context{});
}

void JSCodeWriter::PopContext()
{
	//Debug::Assert(!mContextStack.empty(), "JSCodeWriter: PopContext on empty stack");
	mContextStack.pop_back();
}

JSCodeWriter::Context& JSCodeWriter::CurrentContext()
{
	//Debug::Assert(!mContextStack.empty(), "JSCodeWriter: no active context — did you forget BeginObject/BeginArray/WriteArguments?");
	return mContextStack.back();
}

void JSCodeWriter::WriteCommaIfNeeded()
{
	auto& ctx = CurrentContext();
	if (ctx.hasItems)
		mJSString += ",";
	ctx.hasItems = true;
}

// ----------------- structure -----------------

JSCodeWriter& JSCodeWriter::WriteFunction(std::string funcName, std::vector<std::string> args, std::function<void()> body)
{
	mJSString += "function " + funcName + "(";

	PushContext();
	for (auto& arg : args)
		WriteItem(arg);
	PopContext();

	mJSString += ") {\n";
	body();
	mJSString += "}\n";

	return *this;
}

JSCodeWriter& JSCodeWriter::WriteArrow(std::vector<std::string> args, std::function<void()> body)
{
	mJSString += "(";

	PushContext();
	for (auto& arg : args)
		WriteItem(arg);
	PopContext();

	mJSString += ") => ";
	body();

	return *this;
}

JSCodeWriter& JSCodeWriter::WriteReturn(std::function<void()> body)
{
	mJSString += "return ";
	body();
	mJSString += ";\n";
	return *this;
}

JSCodeWriter& JSCodeWriter::WriteReturnObject(std::function<void()> body)
{
	mJSString += "return ";
	WriteObject(body);
	mJSString += ";\n";
	return *this;
}

JSCodeWriter& JSCodeWriter::WriteAssignment(std::string target, std::function<void()> value)
{
	mJSString += target;
	WriteOperator(JSOperators::Equal);
	value();
	mJSString += ";\n";
	return *this;
}

JSCodeWriter& JSCodeWriter::WriteVariable(std::string varType, std::string varName, std::function<void()> value)
{
	mJSString += varType + " " + varName;
	WriteOperator(JSOperators::Equal);
	value();
	mJSString += ";\n";
	return *this;
}

// ----------------- objects / arrays -----------------

JSCodeWriter& JSCodeWriter::WriteObject(std::function<void()> body)
{
	mJSString += "{";
	PushContext();
	body();
	PopContext();
	mJSString += "}";
	return *this;
}

JSCodeWriter& JSCodeWriter::WriteArray(std::function<void()> body)
{
	mJSString += "[";
	PushContext();
	body();
	PopContext();
	mJSString += "]";
	return *this;
}

JSCodeWriter& JSCodeWriter::WriteProperty(std::string key)
{
	WriteCommaIfNeeded();
	mJSString += key + ": ";
	return *this;
}

JSCodeWriter& JSCodeWriter::WriteMethod(std::string name, std::function<void()> body)
{
	WriteCommaIfNeeded();
	mJSString += name + "() {\n";
	body();
	mJSString += "}\n";
	return *this;
}

JSCodeWriter& JSCodeWriter::WriteSpread(std::string expr)
{
	WriteCommaIfNeeded();
	mJSString += "..." + expr;
	return *this;
}

JSCodeWriter& JSCodeWriter::WriteItem(std::string item)
{
	WriteCommaIfNeeded();
	mJSString += item;
	return *this;
}

JSCodeWriter& JSCodeWriter::WriteItem(std::function<void()> body)
{
	WriteCommaIfNeeded();
	body();
	return *this;
}

// ----------------- calls -----------------

JSCodeWriter& JSCodeWriter::WriteCallExpression(std::string callee)
{
	mJSString += callee + "(";
	PushContext();
	return *this;
}

JSCodeWriter& JSCodeWriter::WriteArguments(std::vector<std::string> args)
{
	for (auto& arg : args)
		WriteItem(arg);
	return *this;
}

JSCodeWriter& JSCodeWriter::WriteEndCallExpression()
{
	PopContext();
	mJSString += ")";
	return *this;
}

// ----------------- literals / raw -----------------

JSCodeWriter& JSCodeWriter::WriteString(std::string value)
{
	mJSString += "'" + value + "'";
	return *this;
}

JSCodeWriter& JSCodeWriter::WriteNumber(std::string value)
{
	mJSString += value;
	return *this;
}

JSCodeWriter& JSCodeWriter::WriteRaw(std::string value)
{
	mJSString += value;
	return *this;
}

JSCodeWriter& JSCodeWriter::WriteOperator(JSOperators op)
{
	switch (op)
	{
	case JSOperators::Equal:
		mJSString += " = ";
		break;
	}
	return *this;
}

std::string JSCodeWriter::GetString() const
{
	return mJSString;
}

void JSCodeWriter::Reset()
{
	mJSString.clear();
	mContextStack.clear();
}