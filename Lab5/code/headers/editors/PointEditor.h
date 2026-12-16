#pragma once
#include "shape_editor.h"
#include "PointShape.h"
#include "PointEditor.h"

class PointEditor : public ShapeEditor
{
public:
	PointEditor(Shape**, int, std::wstring);
	~PointEditor() = default;

	void OnLBdown(HWND) override;
	void OnLBup(HWND)  override;
	void OnMouseMove(HWND) override;
};

PointEditor::PointEditor(Shape** _pcShape, int _pShapeArraySize, std::wstring name) 
	: ShapeEditor(_pcShape, _pShapeArraySize, name)
{
	pShape = new PointShape();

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
	if (currentSlotIndex < shapeArraySize)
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
