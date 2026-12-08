#pragma once

#include <string>
#include "framework.h"
#include "resource2.h"

namespace Module2
{
	extern std::wstring textBuffer; // зберігає вихідний текст, 
									// який буде відображено в основному вікні

	int ModuleFunction(HWND hParent, HINSTANCE hInstance);
}