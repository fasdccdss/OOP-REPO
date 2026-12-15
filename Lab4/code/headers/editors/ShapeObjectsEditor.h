#pragma once
#include "editor.h"
#include <iostream>

class ShapeObjectsEditor
{
public:
	Editor* pCurrentEditor = nullptr;

	static const int shapeArraySize = 116;
	Shape* pcshape[shapeArraySize];

	ShapeObjectsEditor(void);
	~ShapeObjectsEditor();

	void SelectEditor(HWND hWnd, Editor* editor)
	{
		if (pCurrentEditor) delete pCurrentEditor;

		pCurrentEditor = editor;
		SetWindowText(hWnd, pCurrentEditor->GetEditorName().c_str());
	};

	void OnLmbDown(HWND hWnd)
	{
		if (pCurrentEditor == nullptr)
		{
			std::cout << "ERROR: editor pointer is null";
			return;
		}
		pCurrentEditor->OnLBdown(hWnd);
	};
	void OnLmbUp(HWND hWnd)
	{
		if (pCurrentEditor == nullptr)
		{
			std::cout << "ERROR: editor pointer is null";
			return;
		}
		pCurrentEditor->OnLBup(hWnd);
	};
	void OnMouseMove(HWND hWnd)
	{
		if (pCurrentEditor == nullptr)
		{
			std::cout << "ERROR: editor pointer is null";
			return;
		}
		pCurrentEditor->OnMouseMove(hWnd);
	};
	void OnPaint(HWND, HDC);
};

ShapeObjectsEditor::ShapeObjectsEditor()
{

}

/// <summary>
/// Видаляє фігури з масиву
/// </summary>
ShapeObjectsEditor::~ShapeObjectsEditor()
{
	for (int i = 0; i < shapeArraySize; i++)
	{
		delete pcshape[i];
		pcshape[i] = nullptr;
	}
}

/// <summary>
/// Ітерує через весь масив фігур та малює їх
/// </summary>
/// <param name=""></param>
/// <param name=""></param>
void ShapeObjectsEditor::OnPaint(HWND hWnd, HDC hdc)
{
	for (int x = 0; x < shapeArraySize; x++)
	{
		if (pcshape[x] != nullptr)
		{
			pcshape[x]->Show(hdc);
		}
	}
}