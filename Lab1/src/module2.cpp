#pragma once

#include "module2.h"

/* В2 = (15 + 1)mod4 = 0 */

std::wstring Module2::textBuffer{};

static INT_PTR CALLBACK ListBoxProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);

int Module2::ModuleFunction(HWND hParent, HINSTANCE hInstance)
{
    INT_PTR result = DialogBox(hInstance, MAKEINTRESOURCE(IDD_MODULE2_DIALOG), hParent, ListBoxProc); // створює тра відтворює вікно модулю

    if (result == IDOK)
        InvalidateRect(hParent, nullptr, TRUE); // marks the parent window for repaint

    return (int)result;
};

static INT_PTR CALLBACK ListBoxProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_INITDIALOG:
    {
        HWND hwndEditControl = GetDlgItem(hDlg, IDC_EDIT1);
        SetFocus(hwndEditControl);
        return TRUE;
    }
    case WM_COMMAND:
        HWND hwndEditControl = GetDlgItem(hDlg, IDC_EDIT1);

        switch (LOWORD(wParam))
        {
            case IDOK:
            {
                // отримуємо handle до поля вводу тексту
                HWND hwndEditControl = GetDlgItem(hDlg, IDC_EDIT1);

                // знаходимо довжину написаного тексту
                int textLength = SendMessage(hwndEditControl, WM_GETTEXTLENGTH, 0, 0);
                // встановлюємо довжину буферу тексту на довжину написаного тексту
                Module2::textBuffer.resize(textLength + 1);

                // заповгюємо буфер тексту написаним текстом
                SendMessage(hwndEditControl, WM_GETTEXT, textLength + 1, (LPARAM)Module2::textBuffer.data());

                // закінчуємо діалог
                EndDialog(hDlg, LOWORD(wParam));
                return TRUE;
            }
            case IDCANCEL:
            {
                EndDialog(hDlg, LOWORD(wParam));
                return TRUE;
            }
        }
    }
    return FALSE;
}