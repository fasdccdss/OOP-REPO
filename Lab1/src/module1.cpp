#pragma once

#include <string>
#include <iterator> 
#include "module1.h"

/* В1 = 15mod4 = 3 */

HWND hDlgListBox; // handle to the List Box dialog window

static std::wstring groups[] =
{
	L"ІО-X",
	L"ІМ-X",
	L"ІМ-о51"
};

static INT_PTR CALLBACK ListBoxProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);

std::wstring Module1::textBuffer{};

int Module1::ModuleFunction(HWND hParent, HINSTANCE hInstance)
{
    INT_PTR result = DialogBox(hInstance, MAKEINTRESOURCE(IDD_DIALOG1), hParent, ListBoxProc); // створює тра відтворює вікно модулю

    if (result == IDOK)
        InvalidateRect(hParent, nullptr, TRUE); // marks the parent window for repaint

    return (int)result;
};

/// <summary>
/// lParam буде приймати std::wstring - буфер тексту та заповнювати його вміст
/// </summary>
/// <param name="hDlg"></param>
/// <param name="message"></param>
/// <param name="wParam"></param>
/// <param name="lParam"></param>
/// <returns></returns>
static INT_PTR CALLBACK ListBoxProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    // викликається кожний раз, коли діалогове вікно створюється
    case WM_INITDIALOG:
        {
            // отримаємо handle до вікна-списку
            HWND hwndList = GetDlgItem(hDlg, IDC_LISTBOX1);

            // заповнюємо список вікна за допомогою циклічної функції, в якій
            // ми надсилаємо повідомлення LB_ADDSTRING до вікна
            for (int i = 0; i < std::size(groups); i++)
            {
                int index = (int)SendMessage(hwndList, LB_ADDSTRING, 0, (LPARAM)groups[i].data());
                SendMessage(hwndList, LB_SETITEMDATA, index, (LPARAM)i);
            }

            // Set input focus to the list box.
            SetFocus(hwndList);
            return TRUE;
        }
    case WM_COMMAND:
        HWND hwndList = GetDlgItem(hDlg, IDC_LISTBOX1);

        switch (LOWORD(wParam))
        {
        case IDOK:
            {
            // отримуємо індекс обраної комірки
            int index = SendMessage(hwndList, LB_GETCURSEL, 0, 0);

            if (index == LB_ERR || hwndList == 0)
            {
                return FALSE;
            }

            // знаходимо довжину обраного тексту
            int textLength = SendMessage(hwndList, LB_GETTEXTLEN, index, 0);
            if (textLength == LB_ERR) return FALSE;

            // встановлюємо довжину буферу тексту на довжину обраного тексту
            Module1::textBuffer.resize(textLength);

            // записуємо обраний текст до буферу тексту
            SendMessage(hwndList, LB_GETTEXT, index, (LPARAM)Module1::textBuffer.data());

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