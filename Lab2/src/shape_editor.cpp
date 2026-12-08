#pragma once
#include "shape_editor.h"

ShapeEditor::ShapeEditor(Shape** _pcShape, int* _shapeArraySize)
{
	pcShape = _pcShape;
	pShapeArraySize = _shapeArraySize;
}

void ShapeEditor::OnLBdown(HWND hWnd)
{
	lmbIsDown = true;

	POINT pt;
	GetCursorPos(&pt);
	ScreenToClient(hWnd, &pt);

	startCoordinates.x = pt.x;
	startCoordinates.y = pt.y;
};

void ShapeEditor::OnMouseMove(HWND hWnd)
{
	// якщо ліва кнопка миши не зажата, побудова фігури не виконується
	// тому оновлення координат та вмісту вікна не потрібні
	if (lmbIsDown)
	{
		POINT pt;
		GetCursorPos(&pt);
		ScreenToClient(hWnd, &pt);

		endCoordinates.x = pt.x;
		endCoordinates.y = pt.y;

		InvalidateRect(hWnd, NULL, TRUE);
	}
};

void ShapeEditor::OnLBup(HWND hWnd)
{
	POINT pt;
	GetCursorPos(&pt);
	ScreenToClient(hWnd, &pt);

	endCoordinates.x = pt.x;
	endCoordinates.y = pt.y;

	pShape->Set(startCoordinates, endCoordinates);

	// далі треба створити нову фігуру та назначити її як pShape і додати до масиву фігур

	lmbIsDown = false;

	InvalidateRect(hWnd, NULL, TRUE);
};