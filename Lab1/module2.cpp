#include "framework.h"
#include "module2.h"
#include "module2.rh"
#include <vector>

static INT_PTR OnInit(HWND dialog, LPARAM parameter)
{
    SetWindowLongPtrW(dialog, DWLP_USER, parameter);
    const auto *output = reinterpret_cast<std::wstring *>(parameter);
    SetDlgItemTextW(dialog, IDC_INPUT_MOD2, output->c_str());
    return TRUE;
}

static void OnAccept(HWND dialog)
{
    const int length =
        GetWindowTextLengthW(GetDlgItem(dialog, IDC_INPUT_MOD2));
    std::vector<wchar_t> buffer(static_cast<size_t>(length) + 1);
    GetDlgItemTextW(dialog, IDC_INPUT_MOD2, buffer.data(), length + 1);
    auto *output = reinterpret_cast<std::wstring *>(
        GetWindowLongPtrW(dialog, DWLP_USER));
    *output = buffer.data();
    EndDialog(dialog, 1);
}

static INT_PTR CALLBACK DialogProc(HWND dialog, UINT message, WPARAM wParam,
                                   LPARAM lParam)
{
    switch (message)
    {
    case WM_INITDIALOG:
        return OnInit(dialog, lParam);
    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK)
        {
            OnAccept(dialog);
            return TRUE;
        }
        if (LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(dialog, 0);
            return TRUE;
        }
        return FALSE;
    case WM_CLOSE:
        EndDialog(dialog, 0);
        return TRUE;
    default:
        return FALSE;
    }
}

int Func_MOD2(HWND hWnd, std::wstring &result)
{
    HINSTANCE instance = reinterpret_cast<HINSTANCE>(
        GetWindowLongPtrW(hWnd, GWLP_HINSTANCE));
    return static_cast<int>(
        DialogBoxParamW(instance, MAKEINTRESOURCEW(IDD_DIALOG_MOD2), hWnd,
                        DialogProc, reinterpret_cast<LPARAM>(&result)));
}
