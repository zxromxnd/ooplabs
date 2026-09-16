#include "framework.h"
#include "module1.h"
#include "module1.rh"
#include <vector>

static const wchar_t *const groups[] = {L"ІМ-51", L"ІМ-52", L"ІМ-53",
                                        L"ІМ-54", L"ІМ-55"};

static INT_PTR OnInit(HWND dialog, LPARAM parameter)
{
    SetWindowLongPtrW(dialog, DWLP_USER, parameter);
    for (const auto *group : groups)
        SendDlgItemMessageW(dialog, IDC_INPUT_MOD1, LB_ADDSTRING, 0,
                            reinterpret_cast<LPARAM>(group));
    const auto *output = reinterpret_cast<std::wstring *>(parameter);
    LRESULT index = SendDlgItemMessageW(
        dialog, IDC_INPUT_MOD1, LB_FINDSTRINGEXACT, static_cast<WPARAM>(-1),
        reinterpret_cast<LPARAM>(output->c_str()));
    if (index == LB_ERR)
        index = 0;
    SendDlgItemMessageW(dialog, IDC_INPUT_MOD1, LB_SETCURSEL,
                        static_cast<WPARAM>(index), 0);
    return TRUE;
}

static void OnAccept(HWND dialog)
{
    const LRESULT index =
        SendDlgItemMessageW(dialog, IDC_INPUT_MOD1, LB_GETCURSEL, 0, 0);
    if (index == LB_ERR)
        return;
    const LRESULT length =
        SendDlgItemMessageW(dialog, IDC_INPUT_MOD1, LB_GETTEXTLEN,
                            static_cast<WPARAM>(index), 0);
    if (length == LB_ERR)
        return;
    std::vector<wchar_t> buffer(static_cast<size_t>(length) + 1);
    if (SendDlgItemMessageW(
            dialog, IDC_INPUT_MOD1, LB_GETTEXT, static_cast<WPARAM>(index),
            reinterpret_cast<LPARAM>(buffer.data())) == LB_ERR)
        return;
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

int Func_MOD1(HWND hWnd, std::wstring &result)
{
    HINSTANCE instance = reinterpret_cast<HINSTANCE>(
        GetWindowLongPtrW(hWnd, GWLP_HINSTANCE));
    return static_cast<int>(
        DialogBoxParamW(instance, MAKEINTRESOURCEW(IDD_DIALOG_MOD1), hWnd,
                        DialogProc, reinterpret_cast<LPARAM>(&result)));
}
