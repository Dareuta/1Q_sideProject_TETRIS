#pragma once
#include <windows.h>

namespace Time
{
	void Initialize();
	void UpdateTime();
	float GetElapsedTime();
	float GetTotalTime();
}
