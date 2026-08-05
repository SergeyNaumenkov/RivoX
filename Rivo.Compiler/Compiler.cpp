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

// include resolver
#include "IncludeResolver.h"

// JavaScript generator
#include "JsGenerator.h"

#include "Core/ServiceLocator.h"
#include "Core/IFileSystem.h"

#include "Exceptions/ParserException.h"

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
	bool Compile(std::string& fileContent) override;

private:
	Lexer* mLexer;
	Parser* mParser;
	IncludeResolver* mIncludeResolver;
	JavaScriptGenerator* mJSGenerator;

	SemanticAnalysis* mSemanticAnalysis;

	// Interfaces
	IFileSystem* mFileSystem;
};

Compiler::Compiler()
{
	mFileSystem = nullptr;

	mLexer = new Lexer();
	mParser = new Parser();
	mIncludeResolver = new IncludeResolver();
	mJSGenerator = new JavaScriptGenerator();

	mSemanticAnalysis = new SemanticAnalysis();
}

Compiler::~Compiler()
{
	delete mLexer;
	delete mParser;
	delete mIncludeResolver;
	delete mJSGenerator;

	delete mSemanticAnalysis;
}

/// <summary>
/// Initialize compiler
/// </summary>
/// <returns>true or false</returns>
bool Compiler::Initialize()
{
	// Get FileSystem
	std::string fileSystemString = "FileSystem";
	mFileSystem = ServiceLocator::Instance()->Get<IFileSystem>(fileSystemString);
	if (!mFileSystem)
	{
		Debug::PrintError("[Compiler]: Failed load FileSystem Instance!");
		return false;
	}


	return true;
}

/// <summary>
/// Compile source file
/// </summary>
/// <param name="fileContent">string with content of source file</param>
/// <returns>javascript compiled string</returns>
bool Compiler::Compile(std::string& fileContent)
{
	try
	{
		// Call lexer and get tokens from source string
		Debug::PrintMessage("Starting Lexer...");
		mLexer->Initialzie(fileContent);
		mLexer->StartLexer();
		auto tokens = mLexer->GetTokens();

		// Call parser and pass lexer tokens for building the AST Tree
		Debug::PrintMessage("Starting Parser...");
		auto rootNode = mParser->Start(tokens);

		// Call include resolver if include was be detect
		if (rootNode->mIncludeNode)
		{
			// Resolve includes
			mIncludeResolver->Resolve(rootNode->mIncludeNode);

			// Compile included components
			Debug::PrintMessage("Compiling Components...");
			mIncludeResolver->CompileRVXComponent();

			// Merge included styles into bundle
			mIncludeResolver->MergeStyleSheetFiles();

			// Merge included scripts into bundle
			mIncludeResolver->MergeJavaScriptFiles();
		}

		// Call JavaScript generator and build js sources from AST node
		mJSGenerator->Initialize(rootNode);
		mJSGenerator->SetIncludeComponentNodes(mIncludeResolver->GetCompiledComponents());
		mJSGenerator->SetJavaScriptBundle(mIncludeResolver->GetMergedJS());

		// Start semantic analysis
		Debug::PrintMessage("Starting Semantic Analyzer...");
		mSemanticAnalysis->StartAnalysis(rootNode);

		// Start generation 
		std::string compiledJS = "import { h, Rivox } from './modules/Rivox/index.js'\n";

		Debug::PrintMessage("Starting JavaScript Generator...");
		compiledJS += mJSGenerator->StartGenerator();

		// temp
		compiledJS +=
			"\n/* Generate DOM when site is loaded */\n"
			"const app = Rivox.mount(render());\n"
			"document.getElementById('app').appendChild(app);\n";

		// Write style bundle
		mIncludeResolver->WriteStylesBundle();

		// Write JavaScript bundle
		mFileSystem->WriteFile("content\\index.js", compiledJS);

		return true;
	}
	catch (const CompilerException& e)
	{
		Debug::PrintError("{}", e.what());

		return false;
	}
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