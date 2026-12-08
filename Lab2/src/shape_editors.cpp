#pragma once
#include <iostream>
#include "shape_editors.h"

PointEditor::PointEditor(Shape** _pcShape, int* _pShapeArraySize) : ShapeEditor(_pcShape, _pShapeArraySize)
{
	pShape = new PointShape();

	// ітерує через масив фігур та знаходить перший вільний слот
	for (int x = 0; x < *pShapeArraySize; x++)
	{
		if (pcShape[x] == nullptr)
		{
			currentSlotIndex = x;
			pcShape[currentSlotIndex] = pShape;
			return;
		}
	}
};

void PointEditor::OnLBdown(HWND hWnd)
{
	lmbIsDown = true;

	if (!pShape) pShape = new PointShape; // створення нової фігури, якщо її немає
	pcShape[currentSlotIndex] = pShape; // додавання нової фігури до масиву
	// у функції OnLBup() індекс був інкрементований,
	// тож додавання має проходити успішно

	pShape->PreviewMode();

	POINT pt;
	GetCursorPos(&pt);
	ScreenToClient(hWnd, &pt);

	startCoordinates.x = pt.x;
	startCoordinates.y = pt.y;

	pShape->Set(startCoordinates, startCoordinates);

	// інкрементація індексу поточного слота
	if (currentSlotIndex < *pShapeArraySize)
		currentSlotIndex++;

	// онулення вказівника для подальшого створення нової фігури
	pShape = nullptr;

	InvalidateRect(hWnd, NULL, TRUE);
}

void PointEditor::OnMouseMove(HWND hWnd)
{

}

void PointEditor::OnLBup(HWND hWnd)
{

}

//

LineEditor::LineEditor(Shape** _pcShape, int* _pShapeArraySize) : ShapeEditor(_pcShape, _pShapeArraySize)
{
	pShape = new LineShape();

	// ітерує через масив фігур та знаходить перший вільний слот
	for (int x = 0; x < *pShapeArraySize; x++)
	{
		if (pcShape[x] == nullptr)
		{
			currentSlotIndex = x;
			pcShape[currentSlotIndex] = pShape;
			return;
		}
	}
};

void LineEditor::OnLBdown(HWND hWnd)
{
	lmbIsDown = true;

	if (!pShape) pShape = new LineShape; // створення нової фігури, якщо її немає
	pcShape[currentSlotIndex] = pShape; // додавання нової фігури до масиву
	// у функції OnLBup() індекс був інкрементований,
	// тож додавання має проходити успішно

	pShape->PreviewMode();

	POINT pt;
	GetCursorPos(&pt);
	ScreenToClient(hWnd, &pt);

	startCoordinates.x = pt.x;
	startCoordinates.y = pt.y;
}

void LineEditor::OnMouseMove(HWND hWnd)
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

		// знаходження площи, в якій будується новий прямокутник
		RECT rect;

		long rectWidthHalf = abs(endCoordinates.x - startCoordinates.x) + 1;
		long rectHeightHalf = abs(endCoordinates.y - startCoordinates.y) + 1;

		rect.left = startCoordinates.x - rectWidthHalf;
		rect.top = startCoordinates.y - rectHeightHalf;
		rect.right = startCoordinates.x + rectWidthHalf;
		rect.bottom = startCoordinates.y + rectHeightHalf;
		//

		pShape->Set(startCoordinates, endCoordinates);

		InvalidateRect(hWnd, &rect, TRUE);
	}
}


void LineEditor::OnLBup(HWND hWnd)
{
	POINT pt;
	GetCursorPos(&pt);
	ScreenToClient(hWnd, &pt);

	endCoordinates.x = pt.x;
	endCoordinates.y = pt.y;

	pShape->Set(startCoordinates, endCoordinates);
	pShape->DrawMode();
	// інкрементація індексу поточного слота
	if (currentSlotIndex < *pShapeArraySize)
		currentSlotIndex++;

	// онулення вказівника для подальшого створення нової фігури
	pShape = nullptr;

	lmbIsDown = false;

	InvalidateRect(hWnd, NULL, TRUE);
}

//

RectEditor::RectEditor(Shape** _pcShape, int* _pShapeArraySize) : ShapeEditor(_pcShape, _pShapeArraySize)
{
	pShape = new RectShape();

	// ітерує через масив фігур та знаходить перший вільний слот
	for (int x = 0; x < *pShapeArraySize; x++)
	{
		if (pcShape[x] == nullptr)
		{
			currentSlotIndex = x;
			pcShape[currentSlotIndex] = pShape;
			return;
		}
	}
};

void RectEditor::OnLBdown(HWND hWnd)
{
	lmbIsDown = true;

	if (!pShape) pShape = new RectShape; // створення нової фігури, якщо її немає
	pcShape[currentSlotIndex] = pShape; // додавання нової фігури до масиву
										// у функції OnLBup() індекс був інкрементований,
										// тож додавання має проходити успішно

	pShape->PreviewMode();

	POINT pt;
	GetCursorPos(&pt);
	ScreenToClient(hWnd, &pt);

	startCoordinates.x = pt.x;
	startCoordinates.y = pt.y;
}

void RectEditor::OnMouseMove(HWND hWnd)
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

		// знаходження площи, в якій будується новий прямокутник
		RECT rect;

		long rectWidthHalf = abs(endCoordinates.x - startCoordinates.x) + 1;
		long rectHeightHalf = abs(endCoordinates.y - startCoordinates.y) + 1;

		rect.left = startCoordinates.x - rectWidthHalf;
		rect.top = startCoordinates.y - rectHeightHalf;
		rect.right = startCoordinates.x + rectWidthHalf;
		rect.bottom = startCoordinates.y + rectHeightHalf;
		//

		pShape->Set(startCoordinates, endCoordinates);

		InvalidateRect(hWnd, &rect, TRUE);
	}
}

void RectEditor::OnLBup(HWND hWnd)
{
	POINT pt;
	GetCursorPos(&pt);
	ScreenToClient(hWnd, &pt);

	endCoordinates.x = pt.x;
	endCoordinates.y = pt.y;

	pShape->Set(startCoordinates, endCoordinates);
	pShape->DrawMode();
	// інкрементація індексу поточного слота
	if (currentSlotIndex < *pShapeArraySize)
		currentSlotIndex++; 

	// онулення вказівника для подальшого створення нової фігури
	pShape = nullptr;

	lmbIsDown = false;

	InvalidateRect(hWnd, NULL, TRUE);
}

//

EllipseEditor::EllipseEditor(Shape** _pcShape, int* _pShapeArraySize) : ShapeEditor(_pcShape, _pShapeArraySize)
{
	pShape = new EllipseShape;

	// ітерує через масив фігур та знаходить перший вільний слот
	for (int x = 0; x < *pShapeArraySize; x++)
	{
		if (pcShape[x] == nullptr)
		{
			currentSlotIndex = x;
			pcShape[currentSlotIndex] = pShape;
			return;
		}
	}
};

void EllipseEditor::OnLBdown(HWND hWnd)
{
	lmbIsDown = true;

	if (!pShape) pShape = new EllipseShape; // створення нової фігури, якщо її немає
	pcShape[currentSlotIndex] = pShape; // додавання нової фігури до масиву
	// у функції OnLBup() індекс був інкрементований,
	// тож додавання має проходити успішно

	pShape->PreviewMode();

	POINT pt;
	GetCursorPos(&pt);
	ScreenToClient(hWnd, &pt);

	startCoordinates.x = pt.x;
	startCoordinates.y = pt.y;
}

void EllipseEditor::OnMouseMove(HWND hWnd)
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

		// знаходження площи, в якій будується нова фігура
		RECT rect;

		rect.left = startCoordinates.x;
		rect.top = startCoordinates.y;
		rect.right = endCoordinates.x;
		rect.bottom = endCoordinates.y;
		//

		pShape->Set(startCoordinates, endCoordinates);

		InvalidateRect(hWnd, &rect, TRUE);
	}
}

void EllipseEditor::OnLBup(HWND hWnd)
{
	POINT pt;
	GetCursorPos(&pt);
	ScreenToClient(hWnd, &pt);

	endCoordinates.x = pt.x;
	endCoordinates.y = pt.y;

	pShape->Set(startCoordinates, endCoordinates);
	pShape->DrawMode();
	// інкрементація індексу поточного слота
	if (currentSlotIndex < *pShapeArraySize)
		currentSlotIndex++;

	// онулення вказівника для подальшого створення нової фігури
	pShape = nullptr;

	lmbIsDown = false;

	InvalidateRect(hWnd, NULL, TRUE);
}