#pragma once
#include <iostream>
#include "framework.h"
#include "shape.h"

class Editor
{
protected:
	/// <summary>
	/// використовується як назва для відображення обраного редактору
	/// </summary>
	std::wstring editorName;
public:
	Editor(std::wstring name)
	{
		editorName = name;
	};
	virtual ~Editor() = default;
	virtual void OnLBdown(HWND) = 0;
	virtual void OnLBup(HWND) = 0;
	virtual void OnMouseMove(HWND) = 0;

	std::wstring GetEditorName() { return editorName; }
};