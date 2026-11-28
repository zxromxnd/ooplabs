#pragma once
#include <functional>
#include <string>
#include <vector>
#include <windows.h>

struct TableRow
{
    std::wstring name;
    long x1, y1, x2, y2;
};

class MyTable
{
    HWND window = nullptr;
    bool updating = false;
    std::function<void(int)> onSelect, onDelete;
    static INT_PTR CALLBACK DialogProc(HWND, UINT, WPARAM, LPARAM);
    INT_PTR Handle(HWND, UINT, WPARAM, LPARAM);

  public:
    ~MyTable();
    bool Open(HWND owner, HINSTANCE instance,
              std::function<void(int)> select,
              std::function<void(int)> remove);
    void Close();
    bool IsOpen() const;
    void SetRows(const std::vector<TableRow> &rows);
    bool ProcessMessage(MSG &message);
};
