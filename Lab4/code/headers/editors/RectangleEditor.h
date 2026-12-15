#pragma once
#include "shape_editor.h"
#include "RectangleShape.h"
#include "RectangleEditor.h"

class RectEditor : public ShapeEditor
{
public:
	RectEditor(Shape**, int, std::wstring);
	~RectEditor() = default;

	void OnLBdown(HWND) override;
	void OnLBup(HWND)  override;
	void OnMouseMove(HWND) override;
};

RectEditor::RectEditor(Shape** _pcShape, int _pShapeArraySize, std::wstring name)
	: ShapeEditor(_pcShape, _pShapeArraySize, name)
{
	pShape = new RectShape();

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
	if (currentSlotIndex < shapeArraySize)
		currentSlotIndex++;

	// онулення вказівника для подальшого створення нової фігури
	pShape = nullptr;

	lmbIsDown = false;

	InvalidateRect(hWnd, NULL, TRUE);
}