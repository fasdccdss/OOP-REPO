#pragma once
#include "shape_objects_editor.h"

void ShapeObjectsEditor::StartPointEditor(HWND hWnd, ShapeEditor*& pShapeEditor, Shape** pcShape, int arraySize)
{
	SetWindowText(hWnd, L"Крапка");

	if (pShapeEditor) delete pShapeEditor;
	pShapeEditor = new PointEditor(pcShape, arraySize);
};

void ShapeObjectsEditor::StartLineEditor(HWND hWnd, ShapeEditor*& pShapeEditor, Shape** pcShape, int arraySize)
{
	SetWindowText(hWnd, L"Лінія");

	if (pShapeEditor) delete pShapeEditor;
	pShapeEditor = new LineEditor(pcShape, arraySize);
};

void ShapeObjectsEditor::StartRectEditor(HWND hWnd, ShapeEditor*& pShapeEditor, Shape** pcShape, int arraySize)
{
	SetWindowText(hWnd, L"Прямокутник");

	if (pShapeEditor) delete pShapeEditor;
	pShapeEditor = new RectEditor(pcShape, arraySize);
};

void ShapeObjectsEditor::StartEllipseEditor(HWND hWnd, ShapeEditor*& pShapeEditor, Shape** pcShape, int arraySize)
{
	SetWindowText(hWnd, L"Еліпс");

	if (pShapeEditor) delete pShapeEditor;
	pShapeEditor = new EllipseEditor(pcShape, arraySize);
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