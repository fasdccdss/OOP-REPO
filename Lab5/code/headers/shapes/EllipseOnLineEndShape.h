#pragma once
#include "shape.h"

class EllipseLineShape : public LineShape, public EllipseShape
{
public:
    EllipseLineShape(std::wstring name);
    void Show(HDC hdc) override;
};

EllipseLineShape::EllipseLineShape(std::wstring name = L"Гантеля") : Shape(name)
{
    style.outlineColor = (0, 0, 0);
    style.fillColor = RGB(0, 0, 0);
}

void EllipseLineShape::Show(HDC hdc)
{
    HPEN hPen;
    HBRUSH hBrush;

    if (isPreview)
    {
        hPen = CreatePen(PS_DASH, 1, (0, 0, 0));
        hBrush = (HBRUSH)GetStockObject(HOLLOW_BRUSH);
    }
    else
    {
        hPen = CreatePen(PS_SOLID, style.penWidth, style.outlineColor);
        hBrush = CreateSolidBrush(style.fillColor);
    }

    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);

    float ellipseRadius = 9;

    // лінія
    LineShape::Show(hdc);

    LongVector2 oldStart = startPoint;
    LongVector2 oldEnd = endPoint;

    endPoint = startPoint;
    startPoint.x -= ellipseRadius;
    startPoint.y -= ellipseRadius;
    endPoint.x += ellipseRadius;
    endPoint.y += ellipseRadius;
    EllipseShape::Show(hdc);

    startPoint = oldEnd;
    endPoint = oldEnd;
    startPoint.x -= ellipseRadius;
    startPoint.y -= ellipseRadius;
    endPoint.x += ellipseRadius;
    endPoint.y += ellipseRadius;
    EllipseShape::Show(hdc);


    endPoint = oldEnd;
    startPoint = oldStart;
    /*
    MoveToEx(hdc, startPoint.x, startPoint.y, NULL);
    LineTo(hdc, endPoint.x, endPoint.y);

    // еліпс на початку
    Ellipse(hdc, startPoint.x - ellipseRadius, startPoint.y - ellipseRadius,
        startPoint.x + ellipseRadius, startPoint.y + ellipseRadius);
    // еліпс у кінці
    Ellipse(hdc, endPoint.x - ellipseRadius, endPoint.y - ellipseRadius,
        endPoint.x + ellipseRadius, endPoint.y + ellipseRadius);
    */

    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);
}