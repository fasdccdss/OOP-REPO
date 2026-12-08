#pragma once
#include "shape_editors.h"

class ShapeObjectsEditor
{
public:
	static const int shapeArraySize = 116;
	Shape* pcshape[shapeArraySize];

	ShapeObjectsEditor(void);
	~ShapeObjectsEditor();
	void StartPointEditor(HWND, ShapeEditor*&, Shape**, int);
	void StartLineEditor(HWND, ShapeEditor*&, Shape**, int);
	void StartRectEditor(HWND, ShapeEditor*&, Shape**, int);
	void StartEllipseEditor(HWND, ShapeEditor*&, Shape**, int);

	void OnPaint(HWND, HDC);
};