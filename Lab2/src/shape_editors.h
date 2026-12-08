#pragma once
#include "shape_editor.h"

class PointEditor : public ShapeEditor
{
public:
	PointEditor(Shape**, int*);
	~PointEditor() = default;

	void OnLBdown(HWND) override;
	void OnLBup(HWND)  override;
	void OnMouseMove(HWND) override;
};
class LineEditor : public ShapeEditor
{
public:
	LineEditor(Shape**, int*);
	~LineEditor() = default;

	void OnLBdown(HWND) override;
	void OnLBup(HWND)  override;
	void OnMouseMove(HWND) override;
};
class RectEditor : public ShapeEditor
{
public:
	RectEditor(Shape**, int*);
	~RectEditor() = default;

	void OnLBdown(HWND) override;
	void OnLBup(HWND)  override;
	void OnMouseMove(HWND) override;
};
class EllipseEditor : public ShapeEditor
{
public:
	EllipseEditor(Shape**, int*);
	~EllipseEditor() = default;

	void OnLBdown(HWND) override;
	void OnLBup(HWND) override;
	void OnMouseMove(HWND) override;
};