#pragma once
#include "framework.h"
#include "editor.h"

// кожен едітор може мати посилання на один єдиний об'єкт з яким він праціє?
// тоді можна одразу додати цей об'єкт у масив

class ShapeEditor : public Editor
{
protected:
	/// <summary>
	/// вказівник на масив із фігурами
	/// </summary>
	Shape** pcShape;
	int shapeArraySize;
	int currentSlotIndex;
	Shape* pShape = NULL; // вказівник на фігуру з якою ведеться поточна робота
						  
	LongVector2 startCoordinates;
	LongVector2 endCoordinates;
	bool lmbIsDown = false;
public:
	ShapeEditor(Shape** _pcShape, int _shapeArraySize, std::wstring name)
		: Editor(name)
	{
		pcShape = _pcShape;
		shapeArraySize = _shapeArraySize;
	}
	~ShapeEditor() = default;
	/// <summary>
	/// Реєструє початкові координати
	/// </summary>
	/// <param name=""></param>
	virtual void OnLBdown(HWND hWnd)
	{
		lmbIsDown = true;

		POINT pt;
		GetCursorPos(&pt);
		ScreenToClient(hWnd, &pt);

		startCoordinates.x = pt.x;
		startCoordinates.y = pt.y;
	};
	/// <summary>
	/// Реєструє координати кінцевої точки
	/// </summary>
	/// <param name=""></param>
	virtual void OnLBup(HWND hWnd)
	{
		POINT pt;
		GetCursorPos(&pt);
		ScreenToClient(hWnd, &pt);

		endCoordinates.x = pt.x;
		endCoordinates.y = pt.y;

		pShape->Set(startCoordinates, endCoordinates);

		// далі треба створити нову фігуру та назначити її як pShape і додати до масиву фігур

		lmbIsDown = false;

		InvalidateRect(hWnd, NULL, TRUE);
	};
	/// <summary>
	/// Оновлює координати кінцевої точки, доки вони не будуть зареєстровані. 
	/// </summary>
	/// <param name=""></param>
	virtual void OnMouseMove(HWND hWnd)
	{
		// якщо ліва кнопка миши не зажата, побудова фігури не виконується
		// тому оновлення координат та вмісту вікна не потрібні
		if (lmbIsDown)
		{
			POINT pt;
			GetCursorPos(&pt);
			ScreenToClient(hWnd, &pt);

			endCoordinates.x = pt.x;
			endCoordinates.y = pt.y;

			InvalidateRect(hWnd, NULL, TRUE);
		}
	};
	// virtual void OnPaint(HWND);
};