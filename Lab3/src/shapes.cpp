#pragma once
#include "shapes.h"

//
PointShape::PointShape()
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
//
LineShape::LineShape()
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
//
RectShape::RectShape()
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
        hBrush = CreateSolidBrush(style.fillColor);
    }

    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);

    Rectangle(hdc, startPoint.x, startPoint.y,
        endPoint.x, endPoint.y);

    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);
}
//
EllipseShape::EllipseShape()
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