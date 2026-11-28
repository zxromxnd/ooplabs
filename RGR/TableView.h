#pragma once
#define NOMINMAX
#include "TableData.h"
#include <windows.h>
#include <commctrl.h>

class TableViewClass
{
    HWND list = nullptr;
    HWND edit = nullptr;
    TableData data;
    bool changed = false;
    bool finishing = false;
    int editRow = -1, editColumn = -1;
    void Refresh(bool columns);
    void BeginEdit(int row, int column);
    static LRESULT CALLBACK EditProc(HWND, UINT, WPARAM, LPARAM, UINT_PTR,
                                     DWORD_PTR);
    static LRESULT CALLBACK ListProc(HWND, UINT, WPARAM, LPARAM, UINT_PTR,
                                     DWORD_PTR);

  public:
    bool Create(HWND parent, HINSTANCE instance);
    void Resize(int width, int height);
    LRESULT Notify(LPARAM message);
    void FinishEdit(bool accept);
    void Open(const std::filesystem::path &path);
    void Save(const std::filesystem::path &path);
    bool Changed() const
    {
        return changed;
    }
    bool HasTable() const
    {
        return data.ColumnCount() != 0;
    }
};
