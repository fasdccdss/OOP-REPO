#pragma once
#include "shape.h"

class CubeShape : public RectShape, public LineShape
{
public:
    CubeShape(std::wstring name);
    void Show(HDC hdc) override;
};

CubeShape::CubeShape(std::wstring name = L"Куб") : Shape(name)
{
    style.outlineColor = (0, 0, 0);
    style.fillColor = RGB(255, 255, 255);
}

void CubeShape::Show(HDC hdc)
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
        hBrush = (HBRUSH)GetStockObject(HOLLOW_BRUSH);
    }

    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);

    // дистанція, від якої рахуються розміри куба
    long distanceX = abs(endPoint.x - startPoint.x);
    long distanceY = abs(endPoint.y - startPoint.y);

    // фіксуємо виміри куба
    bool fixedCoords = true;
    // багане, але цікавий ефект
    /*
    if (fixedCoords)
    {
        if (distanceX > distanceY)
        {
            distanceY = distanceX;
        }
        else
            distanceX = distanceY;
    }
    */
    // ефект тривимірності
    /*
    if (fixedCoords)
    {
        distanceX = distanceY;
    }
    */
    if (fixedCoords)
    {
        if (distanceX > distanceY)
        {
            distanceY = distanceX;
        }
        else
        {
            distanceX = distanceY;
        }
        endPoint.x = startPoint.x + distanceX;
        endPoint.y = startPoint.y - distanceY;
    }

    LongVector2 oldStart = startPoint;
    LongVector2 oldEnd = endPoint;

    // лицевий прямокутник
    LongVector2 frontRectStart = { startPoint.x, startPoint.y - distanceY * 0.75 };
    LongVector2 frontRectEnd = { startPoint.x + distanceX * 0.75, startPoint.y };

    startPoint = frontRectStart;
    endPoint = frontRectEnd;
    RectShape::Show(hdc);

    // задній прямокутник
    LongVector2 backRectStart = { oldEnd .x - distanceX * 0.75, oldEnd.y };
    LongVector2 backRectEnd = { oldEnd.x, oldEnd.y + distanceY * 0.75 };

    startPoint = backRectStart;
    endPoint = backRectEnd;

    RectShape::Show(hdc);

    // лінії з'єднання //
    startPoint = { oldStart.x, oldStart.y };
    endPoint = { (long)(oldEnd.x - distanceX * 0.75), (long)(oldEnd.y + distanceY * 0.75) };

    LineShape::Show(hdc);

    startPoint = { oldStart.x, (long)(oldStart.y - distanceY * 0.75) };
    endPoint = { (long)(oldEnd.x - distanceX * 0.75), oldEnd.y };

    LineShape::Show(hdc);

    startPoint = { (long)(oldStart.x + distanceX * 0.75), oldStart.y };
    endPoint = { oldEnd.x, (long)(oldEnd.y + distanceY * 0.75) };

    LineShape::Show(hdc);

    startPoint = { (long)(oldStart.x + distanceX * 0.75), (long)(oldStart.y - distanceY * 0.75) };
    endPoint = { oldEnd.x, oldEnd.y };

    LineShape::Show(hdc);

    /*
    // ліва нижня
    MoveToEx(hdc, startPoint.x, startPoint.y, NULL);
    LineTo(hdc, endPoint.x - distanceX * 0.75, endPoint.y + distanceY * 0.75);
    // ліва верхня
    MoveToEx(hdc, startPoint.x, startPoint.y - distanceY * 0.75, NULL);
    LineTo(hdc, endPoint.x - distanceX * 0.75, endPoint.y);
    // права нижня
    MoveToEx(hdc, startPoint.x + distanceX * 0.75, startPoint.y, NULL);
    LineTo(hdc, endPoint.x, endPoint.y + distanceY * 0.75);
    // права верхня
    MoveToEx(hdc, startPoint.x + distanceX * 0.75, startPoint.y - distanceY * 0.75, NULL);
    LineTo(hdc, endPoint.x, endPoint.y);
    */

    startPoint = oldStart;
    endPoint = oldEnd;

    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);
}