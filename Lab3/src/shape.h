#pragma once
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
	ShapeStyle style;
	LongVector2 startPoint;
	LongVector2 endPoint;
public:
	virtual ~Shape() = default;
	void Set(LongVector2, LongVector2);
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