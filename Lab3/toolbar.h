#pragma once
#include "framework.h"
#include <commctrl.h>
#include <vector>

struct Tool
{
    int command;
    const wchar_t *name;
};

class Toolbar
{
    HWND window = nullptr;
    HIMAGELIST images = nullptr;
    std::vector<Tool> tools;

  public:
    ~Toolbar();
    bool Create(HWND parent, HINSTANCE instance, int bitmap,
                std::vector<Tool> items);
    void Resize();
    void Select(int command);
    LRESULT OnNotify(LPARAM data);
};
