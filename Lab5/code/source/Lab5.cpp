// Lab5.cpp : Defines the entry point for the application.
//
#pragma once

#include "framework.h"
#include "Lab5.h"
#include "ShapeObjectsEditor.h"

#include "PointEditor.h"
#include "LineEditor.h"
#include "RectangleEditor.h"
#include "EllipseEditor.h"
#include "CubeEditor.h"
#include "EllipseOnLineEndEditor.h"

#include "ShapeTable.h"
#include "ShapeFileWriter.h"

#include <commctrl.h>
#pragma comment(lib, "comctl32.lib")

#define MAX_LOADSTRING 100

// Global Variables:
HINSTANCE hInst;                                // current instance
WCHAR szTitle[MAX_LOADSTRING];                  // The title bar text
WCHAR szWindowClass[MAX_LOADSTRING];            // the main window class name
//

ShapeObjectsEditor& shapeObjectsEditor = ShapeObjectsEditor::GetInstance();
ShapeFileWriter fileWriter;

TBBUTTON tbb[6]; //масив опису кнопок вікна Toolbar
HWND hToolBar;

//
// Forward declarations of functions included in this code module:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // TODO: Place code here.

    // Initialize global strings
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_LAB2, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // Perform application initialization:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_LAB2));

    MSG msg;

    // Main message loop:
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!ShapeTable::hThisWindow || !IsDialogMessage(ShapeTable::hThisWindow, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int) msg.wParam;
}

//
//  FUNCTION: MyRegisterClass()
//
//  PURPOSE: Registers the window class.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_LAB2));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_LAB2);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   FUNCTION: InitInstance(HINSTANCE, int)
//
//   PURPOSE: Saves instance handle and creates main window
//
//   COMMENTS:
//
//        In this function, we save the instance handle in a global variable and
//        create and display the main program window.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // Store instance handle in our global variable

   HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
      CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);

   if (!hWnd)
   {
      return FALSE;
   }

   // Створення тулбару //

   INITCOMMONCONTROLSEX icex;
   icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
   icex.dwICC = ICC_BAR_CLASSES;

   InitCommonControlsEx(&icex);

   hToolBar = CreateWindowEx(
       0,
       TOOLBARCLASSNAME,
       NULL,
       WS_CHILD | WS_VISIBLE | TBSTYLE_TOOLTIPS,
       0, 0, 0, 0,
       hWnd,
       NULL,
       hInstance,
       NULL
   );

   SendMessage(hToolBar, TB_BUTTONSTRUCTSIZE,
       (WPARAM)sizeof(TBBUTTON), 0);

   // bitmap
   TBADDBITMAP tbab;

   tbab.hInst = hInst;
   tbab.nID = IDB_BITMAP1;

   // Встановлення розміру клітинок bitmap
   SendMessage(
       hToolBar,
       TB_SETBITMAPSIZE,
       0,
       MAKELPARAM(10, 10)
   );

   SendMessage(hToolBar, TB_AUTOSIZE, 0, 0);

   // Завантаження зображень з bitmap
   int bitmapIndex = SendMessage(
       hToolBar,
       TB_ADDBITMAP,
       6,
       (LPARAM)&tbab
   );

   // Завантаження стандартних зображень
   SendMessage(hToolBar, TB_LOADIMAGES,
       (WPARAM)IDB_STD_SMALL_COLOR,
       (LPARAM)HINST_COMMCTRL);

   // Опис кнопок
   tbb[0] = { bitmapIndex, IDM_POINT, TBSTATE_ENABLED, BTNS_BUTTON, {0}, 0, 0 };
   tbb[1] = { bitmapIndex + 1, IDM_LINE, TBSTATE_ENABLED, BTNS_BUTTON, {0}, 0, 0 };
   tbb[2] = { bitmapIndex + 2, IDM_RECT, TBSTATE_ENABLED, BTNS_BUTTON, {0}, 0, 0 };
   tbb[3] = { bitmapIndex + 3, IDM_ELLIPSE, TBSTATE_ENABLED, BTNS_BUTTON, {0}, 0, 0 };
   tbb[4] = { bitmapIndex + 4, 32781, TBSTATE_ENABLED, BTNS_BUTTON, {0}, 0, 0 };
   tbb[5] = { bitmapIndex + 5, 32783, TBSTATE_ENABLED, BTNS_BUTTON, {0}, 0, 0 };

   // Додавання кнопок
   SendMessage(hToolBar, TB_ADDBUTTONS,
       (WPARAM)6, (LPARAM)&tbb);

   // Автоматичне налаштування розміру
   SendMessage(hToolBar, TB_AUTOSIZE, 0, 0);

   //

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   return TRUE;
}

//
//  FUNCTION: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  PURPOSE: Processes messages for the main window.
//
//  WM_COMMAND  - process the application menu
//  WM_PAINT    - Paint the main window
//  WM_DESTROY  - post a quit message and return
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    int wmId, wmEvent;

    switch (message)
    {
    // tooltips для кнопок тулбару
    case WM_NOTIFY:
    {
        LPNMHDR pNMHDR = (LPNMHDR)lParam;

        if (pNMHDR->code == TTN_GETDISPINFOW)
        {
            NMTTDISPINFOW* pInfo = (NMTTDISPINFOW*)lParam;

            switch (pInfo->hdr.idFrom)
            {
            case IDM_POINT:
                lstrcpynW(pInfo->szText, L"Створити точку", 80);
                break;

            case IDM_LINE:
                lstrcpynW(pInfo->szText, L"Створити лінію", 80);
                break;

            case IDM_RECT:
                lstrcpynW(pInfo->szText, L"Створити прямокутник", 80);
                break;

            case IDM_ELLIPSE:
                lstrcpynW(pInfo->szText, L"Створити еліпс", 80);
                break;
            }

            pInfo->lpszText = pInfo->szText;
        }
    }
    break;
    case WM_COMMAND:
    {
        wmId = LOWORD(wParam);
        wmEvent = HIWORD(wParam);
        // Parse the menu selections:
        switch (wmId)
        {
        case IDM_POINT:
        {
            PointEditor* pointEditor =
                new PointEditor(shapeObjectsEditor.pcshape, shapeObjectsEditor.shapeArraySize, L"Крапка");
            shapeObjectsEditor.SelectEditor(hWnd, pointEditor);
        }
            break;
        case IDM_LINE:
        {
            LineEditor* lineEditor =
                new LineEditor(shapeObjectsEditor.pcshape, shapeObjectsEditor.shapeArraySize, L"Лінія");
            shapeObjectsEditor.SelectEditor(hWnd, lineEditor);
        }
            break;
        case IDM_RECT:
        {
            RectEditor* rectEditor =
                new RectEditor(shapeObjectsEditor.pcshape, shapeObjectsEditor.shapeArraySize, L"Прямокутник");
            shapeObjectsEditor.SelectEditor(hWnd, rectEditor);
        }
            break;
        case IDM_ELLIPSE:
        {
            EllipseEditor* ellipseEditor =
                new EllipseEditor(shapeObjectsEditor.pcshape, shapeObjectsEditor.shapeArraySize, L"Еліпс");
            shapeObjectsEditor.SelectEditor(hWnd, ellipseEditor);
        }
            break;
        // "гантеля"
        case 32781:
        {
            EllipseLineEditor* ellipseLineEditor =
                new EllipseLineEditor(shapeObjectsEditor.pcshape, shapeObjectsEditor.shapeArraySize, L"Гантеля");
            shapeObjectsEditor.SelectEditor(hWnd, ellipseLineEditor);
        }
        break;
        // куб
        case 32783:
        {
            CubeEditor* cubeEditor =
                new CubeEditor(shapeObjectsEditor.pcshape, shapeObjectsEditor.shapeArraySize, L"Куб");
            shapeObjectsEditor.SelectEditor(hWnd, cubeEditor);
        }
        break;
        // таблиця
        case 32784:
        {
            ShapeTable::Init(hWnd, hInst, shapeObjectsEditor.pcshape, shapeObjectsEditor.shapeArraySize);
            break;
        }
        case IDM_ABOUT:
            DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
            break;
        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;
        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
    }
    break;
    case WM_LBUTTONDOWN:
        shapeObjectsEditor.OnLmbDown(hWnd); //
        break;
    case WM_LBUTTONUP:
    {
        bool result = shapeObjectsEditor.OnLmbUp(hWnd); //
        // додаємо нову фігуру до таблиці
        ShapeTable::UpdateTable(ShapeTable::hThisWindow);
        // додаємо нову фігуру до файлу таблиці фігур
        int newIndex = shapeObjectsEditor.lastShapeIndex - 1;

        if (newIndex >= 0 &&
            shapeObjectsEditor.pcshape[newIndex] != nullptr)
        {
            bool saved = fileWriter.SaveToFile(
                &shapeObjectsEditor.pcshape[newIndex],
                1
            );

            if (!saved)
            {
                MessageBox(
                    hWnd,
                    L"Failed to write shape to file!",
                    L"Error",
                    MB_ICONERROR
                );
            }
        }
        
    }
        break;
    case WM_MOUSEMOVE:
        shapeObjectsEditor.OnMouseMove(hWnd); //
        break;
    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);

            shapeObjectsEditor.OnPaint(hWnd, hdc); //

            EndPaint(hWnd, &ps);
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// Message handler for about box.
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}
