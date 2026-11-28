#pragma once
#include "my_editor.h"
#include "my_table.h"
#include "toolbar.h"

class Application
{
    MyEditor &editor;
    Toolbar toolbar;
    MyTable table;
    HWND mainWindow = nullptr;
    void RefreshTable();
    void FileCommand(HWND window, bool save);
    int selected = 40003;
    void OnCommand(HWND window, int command);
    void OnInitMenuPopup(HMENU menu);
    LRESULT Handle(HWND window, UINT message, WPARAM wParam, LPARAM lParam);
    static LRESULT CALLBACK WindowProc(HWND window, UINT message,
                                       WPARAM wParam, LPARAM lParam);

  public:
    explicit Application(MyEditor &value) : editor(value) {}
    int Run(HINSTANCE instance, int show);
};
