#pragma once
#include "shape.h"

class LineShape : public virtual Shape
{
public:
    LineShape(std::wstring name);
    void Show(HDC hdc) override;
};

LineShape::LineShape(std::wstring name = L"Лінія") : Shape(name)
{
    style.outlineColor = (0, 0, 0);
    style.fillColor = RGB(0, 0, 0);
}

void LineShape::Show(HDC hdc)
{
    HPEN hPen;
    HBRUSH hBrush;

    if (isPreview)
    {
        // Гумова лінія - суцільна лінія чорного кольору, за варіантом
        hPen = CreatePen(PS_SOLID, 1, (0, 0, 0));
        hBrush = (HBRUSH)GetStockObject(HOLLOW_BRUSH);
    }
    else
    {
        hPen = CreatePen(PS_SOLID, style.penWidth, style.outlineColor);
        hBrush = CreateSolidBrush(style.fillColor);
    }

    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);

    MoveToEx(hdc, startPoint.x, startPoint.y, NULL);
    LineTo(hdc, endPoint.x, endPoint.y);

    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);
}