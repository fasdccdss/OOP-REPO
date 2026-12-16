#pragma once
#include "shape.h"

class PointShape : public Shape
{
public:
    PointShape(std::wstring name);
    void Show(HDC hdc) override;
};

PointShape::PointShape(std::wstring name = L"Крапка") : Shape(name)
{
    style.outlineColor = (0, 0, 0);
    style.fillColor = RGB(0, 0, 0);
}

void PointShape::Show(HDC hdc)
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

    SetPixel(hdc, startPoint.x, startPoint.y, style.outlineColor);

    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);
}