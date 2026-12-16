#pragma once
#include "shape.h"

class RectShape : public virtual Shape
{
public:
    RectShape(std::wstring name);
    void Show(HDC hdc) override;
};

RectShape::RectShape(std::wstring name = L"Прямокутник") : Shape(name)
{
    style.outlineColor = (0, 0, 0);
    // помаранчевий колір заповнення за варіантом
    style.fillColor = RGB(255, 128, 0);
}

void RectShape::Show(HDC hdc)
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
        hBrush = (HBRUSH)GetStockObject(HOLLOW_BRUSH);
        // hBrush = CreateSolidBrush(style.fillColor);
    }

    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);

    Rectangle(hdc, startPoint.x, startPoint.y,
        endPoint.x, endPoint.y);

    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);
}