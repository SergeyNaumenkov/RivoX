/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	HtmlUtils.h
 * Date		Created: 10.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Shared utils for html
 *****************************************************************************/

#pragma once

#include <unordered_set>
#include <string>

namespace RivoX::HtmlUtils
{
	// Check if the current tag is a void tag
	bool IsVoidTag(std::string tagName);
}