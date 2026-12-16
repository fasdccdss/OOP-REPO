#pragma once
#include "shape.h"

class EllipseShape : public virtual Shape
{
public:
    EllipseShape(std::wstring name);
    void Show(HDC hdc) override;
};

EllipseShape::EllipseShape(std::wstring name = L"Еліпс") : Shape(name)
{
    style.outlineColor = (0, 0, 0);
    style.fillColor = RGB(255, 255, 255);
}

void EllipseShape::Show(HDC hdc)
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

    // За варіантом еліпс повинен будуватися від центру до одного з кутів
    long rectWidthHalf;
    long rectHeightHalf;

    rectWidthHalf = abs(endPoint.x - startPoint.x);
    rectHeightHalf = abs(endPoint.y - startPoint.y);

    Ellipse(hdc, startPoint.x - rectWidthHalf, startPoint.y - rectHeightHalf,
        startPoint.x + rectWidthHalf, startPoint.y + rectHeightHalf);

    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);
}