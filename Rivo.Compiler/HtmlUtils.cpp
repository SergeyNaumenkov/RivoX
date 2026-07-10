/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	HtmlUtils.cpp
 * Date		Created: 10.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Shared utils for html
 *****************************************************************************/

#include "HtmlUtils.h"

namespace RivoX::HtmlUtils
{
	// Check if the current tag is a void tag
	bool IsVoidTag(std::string tagName)
	{
		static std::unordered_set<std::string> voidTags =
		{
			 "area",
			 "base",
			 "br",
			 "col",
			 "embed",
			 "hr",
			 "img",
			 "input",
			 "link",
			 "meta",
			 "source",
			 "track",
			 "wbr"
		};

		return voidTags.contains(tagName);
	}
}