#pragma once
#include "shape.h"

class PointShape : public Shape
{
public:
    PointShape();
    void Show(HDC hdc) override;
};

class LineShape : public Shape
{
public:
    LineShape();
    void Show(HDC hdc) override;
};

class RectShape : public Shape
{
public:
    RectShape();
    void Show(HDC hdc) override;
};

class EllipseShape : public Shape
{
public:
    EllipseShape();
    void Show(HDC hdc) override;
};