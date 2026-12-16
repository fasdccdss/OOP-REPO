#pragma once
#include "shape_editor.h"
#include "CubeShape.h"

class CubeEditor : public ShapeEditor
{
public:
	CubeEditor(Shape**, int, std::wstring);
	~CubeEditor() = default;

	void OnLBdown(HWND) override;
	void OnLBup(HWND)  override;
	void OnMouseMove(HWND) override;
};

CubeEditor::CubeEditor(Shape** _pcShape, int _pShapeArraySize, std::wstring name)
	: ShapeEditor(_pcShape, _pShapeArraySize, name)
{
	pShape = new CubeShape();

	// ітерує через масив фігур та знаходить перший вільний слот
	for (int x = 0; x < shapeArraySize; x++)
	{
		if (pcShape[x] == nullptr)
		{
			currentSlotIndex = x;
			pcShape[currentSlotIndex] = pShape;
			return;
		}
	}
};

void CubeEditor::OnLBdown(HWND hWnd)
{
	lmbIsDown = true;

	if (!pShape) pShape = new CubeShape; // створення нової фігури, якщо її немає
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

void CubeEditor::OnMouseMove(HWND hWnd)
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

		// знаходження площи
		/*
		RECT rect;

		long rectWidthHalf = abs(endCoordinates.x - startCoordinates.x) + 1;
		long rectHeightHalf = abs(endCoordinates.y - startCoordinates.y) + 1;

		rect.left = startCoordinates.x - rectWidthHalf;
		rect.top = startCoordinates.y - rectHeightHalf;
		rect.right = startCoordinates.x + rectWidthHalf;
		rect.bottom = startCoordinates.y + rectHeightHalf;
		*/
		//

		pShape->Set(startCoordinates, endCoordinates);

		InvalidateRect(hWnd, NULL, TRUE);
	}
}


void CubeEditor::OnLBup(HWND hWnd)
{
	POINT pt;
	GetCursorPos(&pt);
	ScreenToClient(hWnd, &pt);

	endCoordinates.x = pt.x;
	endCoordinates.y = pt.y;

	pShape->Set(startCoordinates, endCoordinates);
	pShape->DrawMode();
	// інкрементація індексу поточного слота
	if (currentSlotIndex < shapeArraySize)
		currentSlotIndex++;

	// онулення вказівника для подальшого створення нової фігури
	pShape = nullptr;

	lmbIsDown = false;

	InvalidateRect(hWnd, NULL, TRUE);
}