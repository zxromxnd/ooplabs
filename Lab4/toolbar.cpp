#include "toolbar.h"
#include <utility>

Toolbar::~Toolbar()
{
    if (IsWindow(window))
        DestroyWindow(window);
    if (images)
        ImageList_Destroy(images);
}

bool Toolbar::Create(HWND parent, HINSTANCE instance, int bitmap,
                     std::vector<Tool> items)
{
    tools = std::move(items);
    window = CreateWindowExW(
        0, TOOLBARCLASSNAMEW, nullptr,
        WS_CHILD | WS_VISIBLE | TBSTYLE_FLAT | TBSTYLE_TOOLTIPS | CCS_TOP,
        0, 0, 0, 0, parent, nullptr, instance, nullptr);
    if (!window)
        return false;
    SendMessageW(window, TB_BUTTONSTRUCTSIZE, sizeof(TBBUTTON), 0);
    images = ImageList_LoadImageW(instance, MAKEINTRESOURCEW(bitmap), 24, 0,
                                  RGB(255, 0, 255), IMAGE_BITMAP,
                                  LR_CREATEDIBSECTION);
    if (!images)
        return false;
    SendMessageW(window, TB_SETIMAGELIST, 0,
                 reinterpret_cast<LPARAM>(images));
    for (size_t i = 0; i < tools.size(); ++i)
    {
        TBBUTTON button{};
        button.iBitmap = static_cast<int>(i);
        button.idCommand = tools[i].command;
        button.fsState = TBSTATE_ENABLED;
        button.fsStyle = BTNS_CHECKGROUP;
        button.iString = -1;
        if (!SendMessageW(window, TB_ADDBUTTONSW, 1,
                          reinterpret_cast<LPARAM>(&button)))
            return false;
    }
    Resize();
    return true;
}

void Toolbar::Resize()
{
    SendMessageW(window, TB_AUTOSIZE, 0, 0);
    RedrawWindow(window, nullptr, nullptr,
                 RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
}

void Toolbar::Select(int command)
{
    for (const auto &tool : tools)
        SendMessageW(window, TB_CHECKBUTTON, tool.command,
                     MAKELONG(tool.command == command, 0));
}

LRESULT Toolbar::OnNotify(LPARAM data)
{
    auto *header = reinterpret_cast<NMHDR *>(data);
    if (header && header->code == TTN_GETDISPINFOW)
    {
        auto *tip = reinterpret_cast<NMTTDISPINFOW *>(data);
        for (const auto &tool : tools)
            if (header->idFrom == static_cast<UINT_PTR>(tool.command))
                tip->lpszText = const_cast<wchar_t *>(tool.name);
    }
    return 0;
}
