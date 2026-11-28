#include "my_table.h"
#include <algorithm>
#include <commctrl.h>
#include <utility>

MyTable::~MyTable()
{
    Close();
}
bool MyTable::IsOpen() const
{
    return IsWindow(window) != FALSE;
}
void MyTable::Close()
{
    if (IsOpen())
        DestroyWindow(window);
    window = nullptr;
}
bool MyTable::ProcessMessage(MSG &message)
{
    return IsOpen() && IsDialogMessageW(window, &message);
}
bool MyTable::Open(HWND owner, HINSTANCE instance,
                   std::function<void(int)> select,
                   std::function<void(int)> remove)
{
    onSelect = std::move(select);
    onDelete = std::move(remove);
    window = CreateDialogParamW(instance, MAKEINTRESOURCEW(201), owner,
                                DialogProc, reinterpret_cast<LPARAM>(this));
    if (!window)
        return false;
    ShowWindow(window, SW_SHOW);
    return true;
}
void MyTable::SetRows(const std::vector<TableRow> &rows)
{
    if (!IsOpen())
        return;
    HWND list = GetDlgItem(window, 501);
    int selection = ListView_GetNextItem(list, -1, LVNI_SELECTED);
    updating = true;
    SendMessageW(list, WM_SETREDRAW, FALSE, 0);
    ListView_DeleteAllItems(list);
    for (size_t i = 0; i < rows.size(); ++i)
    {
        const auto &row = rows[i];
        LVITEMW item{};
        item.mask = LVIF_TEXT;
        item.iItem = static_cast<int>(i);
        item.pszText = const_cast<wchar_t *>(row.name.c_str());
        ListView_InsertItem(list, &item);
        long values[]{row.x1, row.y1, row.x2, row.y2};
        for (int col = 0; col < 4; ++col)
        {
            std::wstring text = std::to_wstring(values[col]);
            ListView_SetItemText(list, item.iItem, col + 1, text.data());
        }
    }
    if (selection >= 0 && static_cast<size_t>(selection) < rows.size())
        ListView_SetItemState(list, selection, LVIS_SELECTED | LVIS_FOCUSED,
                              LVIS_SELECTED | LVIS_FOCUSED);
    SendMessageW(list, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(list, nullptr, TRUE);
    updating = false;
    if (onSelect)
        onSelect(ListView_GetNextItem(list, -1, LVNI_SELECTED));
}
INT_PTR CALLBACK MyTable::DialogProc(HWND window, UINT message,
                                     WPARAM wParam, LPARAM lParam)
{
    auto *table =
        reinterpret_cast<MyTable *>(GetWindowLongPtrW(window, DWLP_USER));
    if (message == WM_INITDIALOG)
    {
        table = reinterpret_cast<MyTable *>(lParam);
        SetWindowLongPtrW(window, DWLP_USER,
                          reinterpret_cast<LONG_PTR>(table));
    }
    return table ? table->Handle(window, message, wParam, lParam) : FALSE;
}
INT_PTR MyTable::Handle(HWND dialog, UINT message, WPARAM wParam,
                        LPARAM lParam)
{
    switch (message)
    {
    case WM_INITDIALOG: {
        HWND list = GetDlgItem(dialog, 501);
        ListView_SetExtendedListViewStyle(list, LVS_EX_FULLROWSELECT |
                                                    LVS_EX_GRIDLINES |
                                                    LVS_EX_DOUBLEBUFFER);
        const wchar_t *names[]{L"Назва", L"x1", L"y1", L"x2", L"y2"};
        for (int i = 0; i < 5; ++i)
        {
            LVCOLUMNW col{};
            col.mask = LVCF_TEXT | LVCF_WIDTH;
            col.cx = i == 0 ? 180 : 65;
            col.pszText = const_cast<wchar_t *>(names[i]);
            ListView_InsertColumn(list, i, &col);
        }
        return TRUE;
    }
    case WM_SIZE: {
        RECT area{};
        GetClientRect(dialog, &area);
        MoveWindow(GetDlgItem(dialog, 501), 8, 8,
                   (std::max)(1L, area.right - 16),
                   (std::max)(1L, area.bottom - 52), TRUE);
        MoveWindow(GetDlgItem(dialog, 502), 8,
                   (std::max)(8L, area.bottom - 35), 100, 27, TRUE);
        MoveWindow(GetDlgItem(dialog, IDCANCEL),
                   (std::max)(115L, area.right - 108),
                   (std::max)(8L, area.bottom - 35), 100, 27, TRUE);
        return TRUE;
    }
    case WM_NOTIFY: {
        auto *header = reinterpret_cast<NMHDR *>(lParam);
        if (header->idFrom == 501 && header->code == LVN_ITEMCHANGED &&
            !updating && onSelect)
            onSelect(
                ListView_GetNextItem(header->hwndFrom, -1, LVNI_SELECTED));
        return FALSE;
    }
    case WM_COMMAND:
        if (LOWORD(wParam) == 502 && onDelete)
            onDelete(ListView_GetNextItem(GetDlgItem(dialog, 501), -1,
                                          LVNI_SELECTED));
        else if (LOWORD(wParam) == IDCANCEL)
            DestroyWindow(dialog);
        return TRUE;
    case WM_CLOSE:
        DestroyWindow(dialog);
        return TRUE;
    case WM_NCDESTROY:
        window = nullptr;
        return FALSE;
    }
    return FALSE;
}
