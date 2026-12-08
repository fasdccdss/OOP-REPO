#pragma once
#include "shape_editors.h"

class ShapeObjectsEditor
{
public:
	Shape** pcshape; // динамічний масив фігур за варіантом
	int shapeArraySize = 115; // За варіантом

	ShapeObjectsEditor(void);
	~ShapeObjectsEditor();
	void StartPointEditor(HWND, ShapeEditor*&, Shape**, int* pArraySize);
	void StartLineEditor(HWND, ShapeEditor*&, Shape**, int* pArraySize);
	void StartRectEditor(HWND, ShapeEditor*&, Shape**, int* pArraySize);
	void StartEllipseEditor(HWND, ShapeEditor*&, Shape**, int* pArraySize);

	void OnPaint(HWND, HDC);
};