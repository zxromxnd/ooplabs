#include "TableView.h"
#include <algorithm>

bool TableViewClass::Create(HWND parent, HINSTANCE instance)
{
    list = CreateWindowExW(WS_EX_CLIENTEDGE, WC_LISTVIEWW, nullptr,
                           WS_CHILD | WS_VISIBLE | WS_TABSTOP | LVS_REPORT |
                               LVS_SINGLESEL | LVS_OWNERDATA |
                               LVS_SHOWSELALWAYS,
                           0, 0, 0, 0, parent, reinterpret_cast<HMENU>(100),
                           instance, nullptr);
    if (!list)
        return false;
    SetWindowSubclass(list, ListProc, 1, reinterpret_cast<DWORD_PTR>(this));
    ListView_SetExtendedListViewStyle(list, LVS_EX_FULLROWSELECT |
                                                LVS_EX_GRIDLINES |
                                                LVS_EX_DOUBLEBUFFER);
    SendMessageW(list, WM_SETFONT,
                 reinterpret_cast<WPARAM>(GetStockObject(DEFAULT_GUI_FONT)),
                 TRUE);
    return true;
}
LRESULT CALLBACK TableViewClass::ListProc(HWND window, UINT message,
                                          WPARAM key, LPARAM param,
                                          UINT_PTR, DWORD_PTR value)
{
    auto *view = reinterpret_cast<TableViewClass *>(value);
    if (message == WM_NOTIFY)
    {
        auto *notice = reinterpret_cast<NMHDR *>(param);
        if (notice->hwndFrom == ListView_GetHeader(window) &&
            notice->code == NM_RCLICK)
            return view->Notify(param);
    }
    if (message == WM_NCDESTROY)
        RemoveWindowSubclass(window, ListProc, 1);
    return DefSubclassProc(window, message, key, param);
}
void TableViewClass::Resize(int width, int height)
{
    FinishEdit(true);
    MoveWindow(list, 0, 0, std::max(1, width), std::max(1, height), TRUE);
}
void TableViewClass::Refresh(bool columns)
{
    SendMessageW(list, WM_SETREDRAW, FALSE, 0);
    if (columns)
    {
        ListView_SetItemCount(list, 0);
        while (ListView_DeleteColumn(list, 0))
        {
        }
        for (size_t col = 0; col <= data.ColumnCount(); ++col)
        {
            std::wstring name = col ? data.Header(col - 1) : L"№";
            LVCOLUMNW item{};
            item.mask = LVCF_TEXT | LVCF_WIDTH;
            item.cx = col ? 190 : 65;
            item.pszText = name.data();
            ListView_InsertColumn(list, static_cast<int>(col), &item);
        }
    }
    ListView_SetItemCountEx(list, static_cast<int>(data.RowCount()), 0);
    HWND header = ListView_GetHeader(list);
    for (int col = 0; col < Header_GetItemCount(header); ++col)
    {
        HDITEMW item{};
        item.mask = HDI_FORMAT;
        Header_GetItem(header, col, &item);
        item.fmt &= ~(HDF_SORTUP | HDF_SORTDOWN);
        if (col == data.SortColumn())
            item.fmt |= data.Direction() == 1   ? HDF_SORTUP
                        : data.Direction() == 2 ? HDF_SORTDOWN
                                                : 0;
        Header_SetItem(header, col, &item);
    }
    ListView_SetItemState(list, -1, 0, LVIS_SELECTED | LVIS_FOCUSED);
    SendMessageW(list, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(list, nullptr, TRUE);
}
void TableViewClass::Open(const std::filesystem::path &path)
{
    FinishEdit(true);
    data.Load(path);
    changed = false;
    Refresh(true);
}
void TableViewClass::Save(const std::filesystem::path &path)
{
    FinishEdit(true);
    data.Save(path);
    changed = false;
}
LRESULT TableViewClass::Notify(LPARAM message)
{
    auto *notice = reinterpret_cast<NMHDR *>(message);
    if (notice->hwndFrom != list &&
        notice->hwndFrom != ListView_GetHeader(list))
        return 0;
    if (notice->code == LVN_GETDISPINFOW)
    {
        auto *info = reinterpret_cast<NMLVDISPINFOW *>(message);
        if ((info->item.mask & LVIF_TEXT) && info->item.iItem >= 0 &&
            static_cast<size_t>(info->item.iItem) < data.RowCount())
        {
            auto text = data.Cell(info->item.iItem, info->item.iSubItem);
            lstrcpynW(info->item.pszText, text.c_str(),
                      info->item.cchTextMax);
        }
    }
    else if (notice->code == NM_RCLICK)
    {
        HWND header = ListView_GetHeader(list);
        DWORD position = GetMessagePos();
        POINT point{static_cast<short>(LOWORD(position)),
                    static_cast<short>(HIWORD(position))};
        ScreenToClient(header, &point);
        HDHITTESTINFO hit{};
        hit.pt = point;
        int column = static_cast<int>(SendMessageW(
            header, HDM_HITTEST, 0, reinterpret_cast<LPARAM>(&hit)));
        if (column >= 0 && (hit.flags & HHT_ONHEADER) && HasTable())
        {
            FinishEdit(true);
            data.Sort(static_cast<size_t>(column));
            changed = true;
            Refresh(false);
        }
    }
    else if (notice->code == NM_DBLCLK)
    {
        auto *click = reinterpret_cast<NMITEMACTIVATE *>(message);
        BeginEdit(click->iItem, click->iSubItem);
    }
    else if (notice->code == LVN_BEGINSCROLL)
        FinishEdit(true);
    return 0;
}
void TableViewClass::BeginEdit(int row, int column)
{
    FinishEdit(true);
    if (row < 0 || column <= 0)
        return;
    RECT area{};
    ListView_GetSubItemRect(list, row, column, LVIR_BOUNDS, &area);
    editRow = row;
    editColumn = column;
    auto text = data.Cell(row, column);
    edit = CreateWindowExW(
        0, L"EDIT", text.c_str(),
        WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL, area.left,
        area.top, area.right - area.left, area.bottom - area.top, list,
        nullptr, GetModuleHandleW(nullptr), nullptr);
    if (!edit)
        return;
    SendMessageW(edit, WM_SETFONT, SendMessageW(list, WM_GETFONT, 0, 0),
                 TRUE);
    SendMessageW(edit, EM_SETLIMITTEXT, 4096, 0);
    SetWindowSubclass(edit, EditProc, 1, reinterpret_cast<DWORD_PTR>(this));
    SetFocus(edit);
    SendMessageW(edit, EM_SETSEL, 0, -1);
}
void TableViewClass::FinishEdit(bool accept)
{
    if (!edit || finishing)
        return;
    finishing = true;
    if (accept)
    {
        std::wstring value(
            static_cast<size_t>(GetWindowTextLengthW(edit)) + 1, L'\0');
        GetWindowTextW(edit, value.data(), static_cast<int>(value.size()));
        value.resize(value.size() - 1);
        if (value.find_first_of(L"\t\r\n") == std::wstring::npos)
        {
            data.Edit(editRow, editColumn, std::move(value));
            changed = true;
        }
    }
    RemoveWindowSubclass(edit, EditProc, 1);
    DestroyWindow(edit);
    edit = nullptr;
    finishing = false;
    Refresh(false);
}
LRESULT CALLBACK TableViewClass::EditProc(HWND window, UINT message,
                                          WPARAM key, LPARAM param,
                                          UINT_PTR, DWORD_PTR value)
{
    auto *view = reinterpret_cast<TableViewClass *>(value);
    if (message == WM_GETDLGCODE)
        return DLGC_WANTALLKEYS;
    if (message == WM_KEYDOWN && (key == VK_RETURN || key == VK_ESCAPE))
    {
        view->FinishEdit(key == VK_RETURN);
        SetFocus(view->list);
        return 0;
    }
    if (message == WM_KILLFOCUS)
    {
        view->FinishEdit(true);
        return 0;
    }
    return DefSubclassProc(window, message, key, param);
}
