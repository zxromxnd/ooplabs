#pragma once
#include "my_editor.h"
#include "toolbar.h"

class Application
{
    MyEditor &editor;
    Toolbar toolbar;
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
