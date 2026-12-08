#pragma once
#include "framework.h"
#include "shape.h"

class Editor
{
public:
	virtual ~Editor() = default;
	virtual void OnLBdown(HWND) = 0;
	virtual void OnLBup(HWND) = 0;
	virtual void OnMouseMove(HWND) = 0;
};