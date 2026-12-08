#pragma once
#include "framework.h"
#include "editor.h"
#include "shapes.h"

// кожен едітор може мати посилання на один єдиний об'єкт з яким він праціє?
// тоді можна одразу додати цей об'єкт у масив

class ShapeEditor : public Editor
{
protected:
	/// <summary>
	/// вказівник на масив із фігурами
	/// </summary>
	Shape** pcShape;
	int* pShapeArraySize;
	int currentSlotIndex;
	Shape* pShape = NULL; // вказівник на фігуру з якою ведеться поточна робота
						  
	LongVector2 startCoordinates;
	LongVector2 endCoordinates;
	bool lmbIsDown = false;
public:
	ShapeEditor(Shape**, int*);
	~ShapeEditor() = default;
	/// <summary>
	/// Реєструє початкові координати
	/// </summary>
	/// <param name=""></param>
	virtual void OnLBdown(HWND);
	/// <summary>
	/// Реєструє координати кінцевої точки
	/// </summary>
	/// <param name=""></param>
	virtual void OnLBup(HWND);
	/// <summary>
	/// Оновлює координати кінцевої точки, доки вони не будуть зареєстровані. 
	/// </summary>
	/// <param name=""></param>
	virtual void OnMouseMove(HWND);
	// virtual void OnPaint(HWND);
};