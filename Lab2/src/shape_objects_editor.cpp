#pragma once
#include "shape_objects_editor.h"

void ShapeObjectsEditor::StartPointEditor(HWND hWnd, ShapeEditor*& pShapeEditor, Shape** pcShape, int* pArraySize)
{
	SetWindowText(hWnd, L"Крапка");

	if (pShapeEditor) delete pShapeEditor;
	pShapeEditor = new PointEditor(pcShape, pArraySize);
};

void ShapeObjectsEditor::StartLineEditor(HWND hWnd, ShapeEditor*& pShapeEditor, Shape** pcShape, int* pArraySize)
{
	SetWindowText(hWnd, L"Лінія");

	if (pShapeEditor) delete pShapeEditor;
	pShapeEditor = new LineEditor(pcShape, pArraySize);
};

void ShapeObjectsEditor::StartRectEditor(HWND hWnd, ShapeEditor*& pShapeEditor, Shape** pcShape, int* pArraySize)
{
	SetWindowText(hWnd, L"Прямокутник");

	if (pShapeEditor) delete pShapeEditor;
	pShapeEditor = new RectEditor(pcShape, pArraySize);
};

void ShapeObjectsEditor::StartEllipseEditor(HWND hWnd, ShapeEditor*& pShapeEditor, Shape** pcShape, int* pArraySize)
{
	SetWindowText(hWnd, L"Еліпс");

	if (pShapeEditor) delete pShapeEditor;
	pShapeEditor = new EllipseEditor(pcShape, pArraySize);
};

/// <summary>
/// Ініціалізує вказівники масиву фігур
/// </summary>
/// <param name=""></param>
ShapeObjectsEditor::ShapeObjectsEditor()
{
	pcshape = new Shape * [shapeArraySize] {};
}

/// <summary>
/// Видаляє масив фігур
/// </summary>
ShapeObjectsEditor::~ShapeObjectsEditor()
{
	for (int i = 0; i < shapeArraySize; i++)
	{
		delete pcshape[i];
	}

	delete[] pcshape;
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