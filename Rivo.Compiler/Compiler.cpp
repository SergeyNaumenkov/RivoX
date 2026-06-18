/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	Compiler.cpp
 * Date		Created: 16.06.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Shared class for rivox source files
 *****************************************************************************/
 
#include "Core/Debug.h"
#include "ICompiler.h"

// lexer
#include "Lexer.h"

// parser
#include "Parser.h"

bool gWasCreated = false;
class Compiler : public ICompiler
{
public:
	Compiler();
	~Compiler();

	// Initialize compiler
	bool Initialize() override;

	// Compile source file
	// output javascript string
	std::string Compile(std::string& fileContent) override;

private:
	Lexer* mLexer;
	Parser* mParser;
};

Compiler::Compiler()
{
	mLexer = new Lexer();
	mParser = new Parser();
}

Compiler::~Compiler()
{
	delete mLexer;
	delete mParser;
}

/// <summary>
/// Initialize compiler
/// </summary>
/// <returns>true or false</returns>
bool Compiler::Initialize()
{
	return true;
}

/// <summary>
/// Compile source file
/// </summary>
/// <param name="fileContent">string with content of source file</param>
/// <returns>javascript compiled string</returns>
std::string Compiler::Compile(std::string& fileContent)
{
	// Call lexer and get tokens from source string
	mLexer->Initialzie(fileContent);
	mLexer->StartLexer();
	auto tokens = mLexer->GetTokens();

	// Call parser and pass lexer tokens for building the AST Tree
	auto rootNode = mParser->Start(tokens);

	return std::string();
}

extern "C"
{
	__declspec(dllexport) ICompiler* CreateCompiler()
	{
		if (gWasCreated)
		{
			Debug::PrintError("Compiler class was be created! Use ServiceLocator for get this class!");
			return nullptr;
		}

		gWasCreated = true;

		return new Compiler();
	}
}