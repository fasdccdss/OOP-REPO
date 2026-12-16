#pragma once
#include <framework.h>
#include <iostream>
#include <string>
#include "TableResource.h"
#include "shape.h"

namespace ShapeTable
{
	HWND hThisWindow = NULL;
	Shape** pShapeArray = nullptr;
	int arraySize;
	int currentIndex;

	INT_PTR CALLBACK DialogueProcess(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

	static void PopulateTable(HWND hWnd)
	{
		HWND hwndList = GetDlgItem(hWnd, IDC_LIST1);

		int tabStops[] = { 100, 220 }; //

		SendMessage(hwndList, LB_SETTABSTOPS, 2, (LPARAM)tabStops);

		SendMessageW(hwndList, LB_ADDSTRING, 0, (LPARAM)L"Фігура\tПочаткові координати\tКінцеві координати");

		int x = 0;

		for (x; x < arraySize; x++)
		{
			Shape* shape = pShapeArray[x];

			if (!shape)
			{
				x--;
				return;
			}

			LongVector2 start = shape->GetStartPoint();
			LongVector2 end = shape->GetEndPoint();

			std::wstring row =
				shape->GetShapeName() + L"\t(" +
				std::to_wstring(start.x) + L", " +
				std::to_wstring(start.y) + L")\t(" +
				std::to_wstring(end.x) + L", " +
				std::to_wstring(end.y) + L")";

			SendMessageW(hwndList, LB_ADDSTRING, 0,
				(LPARAM)row.c_str());
		}

		currentIndex = x;
	}

	void UpdateTable(HWND hWnd)
	{
		HWND hwndList = GetDlgItem(hWnd, IDC_LIST1);

		SendMessage(hwndList, LB_RESETCONTENT, 0, 0);
		PopulateTable(hWnd);
	}

	HWND Init(HWND hWnd, HINSTANCE hInst, Shape** shapeArray, int _arraySize)
	{
		pShapeArray = shapeArray;
		arraySize = _arraySize;

		if (hThisWindow && IsWindow(hThisWindow))
		{
			SetForegroundWindow(hThisWindow);
			return hThisWindow;
		}

		hThisWindow = CreateDialog(
			hInst,
			MAKEINTRESOURCE(IDD_TABLE_DIALOG),
			hWnd,
			DialogueProcess
		);

		if (hThisWindow)
			ShowWindow(hThisWindow, SW_SHOW);

		return hThisWindow;
	}

	INT_PTR CALLBACK DialogueProcess(HWND hWnd, UINT message,
		WPARAM wParam, LPARAM lParam)
	{
		switch (message)
		{
		case WM_INITDIALOG:
		{
			// отримаємо handle до вікна-списку
			HWND hwndList = GetDlgItem(hWnd, IDC_LIST1);

			PopulateTable(hWnd); // заповнюємо список

			SetFocus(hwndList);
			return FALSE;
		}
		case WM_COMMAND:
			switch (LOWORD(wParam))
			{
			case WM_CLOSE:
				DestroyWindow(hWnd);
				return TRUE;
			case IDOK:
			{
				DestroyWindow(hWnd);
				return TRUE;
			}
			case IDCANCEL:
			{
				DestroyWindow(hWnd);
				return TRUE;
			}
			default: break;
			}
			return FALSE;
		case WM_DESTROY:
			hThisWindow = NULL;
			return TRUE;
		}
		return FALSE;
	}
}