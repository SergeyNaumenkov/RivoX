/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	StopWatch.h
 * Date		Created: 12.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Low level timer for smthgs
 *****************************************************************************/

#pragma once

#include <chrono>

class StopWatch
{
public:
	StopWatch()
	{

	}

	// Start meassure
	void Start()
	{
		mStart = std::chrono::steady_clock::now();
	}

	// Stop meassure
	void Stop()
	{
		mStop = std::chrono::steady_clock::now();
	}

	// Get elapsed in MS
	long long GetElapsedMs() const
	{
		return std::chrono::duration_cast<std::chrono::milliseconds>(mStop - mStart).count();
	}

private:
	std::chrono::steady_clock::time_point mStart;
	std::chrono::steady_clock::time_point mStop;
};

