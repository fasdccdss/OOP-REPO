#pragma once

#include "framework.h"
#include "resource1.h"

namespace Module1
{
	extern std::wstring textBuffer; // зберігає вихідний текст, 
									// який буде відображено в основному вікні

	int ModuleFunction(HWND hParent, HINSTANCE hInstance);
}