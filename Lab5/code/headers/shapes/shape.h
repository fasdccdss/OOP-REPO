#pragma once
#include <iostream>
#include "framework.h"

// Сберігає параметри малювання фігури
struct ShapeStyle {
	COLORREF outlineColor;
	COLORREF fillColor;
	int penWidth = 1;
};

struct LongVector2
{
	long x, y;
};

class Shape
{
protected:
	/// <summary>
	/// Помічає, що фігура повинна бути помічена "гумовим" слідом
	/// </summary>
	bool isPreview = false;
	std::wstring shapeName;
	ShapeStyle style;
	LongVector2 startPoint;
	LongVector2 endPoint;
public:
	Shape(std::wstring _shapeName) { shapeName = _shapeName; };
	virtual ~Shape() = default;
	void Set(LongVector2, LongVector2);
	LongVector2 GetStartPoint() { return startPoint; };
	LongVector2 GetEndPoint() { return endPoint; };
	std::wstring GetShapeName() { return shapeName; };
	/// <summary>
	/// помічає фігуру для відмальовки "гумового" сліду
	/// </summary>
	void PreviewMode()
	{
		isPreview = true;
	}
	/// <summary>
	/// помічає фігуру для звичайної відмальовки
	/// </summary>
	void DrawMode()
	{
		isPreview = false;
	}
	virtual void Show(HDC hdc) = 0;
};