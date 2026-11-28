#include "application.h"
#include "cube_shape.h"
#include "ellipse_shape.h"
#include "line_oo_shape.h"
#include "line_shape.h"
#include "point_shape.h"
#include "rect_shape.h"
#include "resource.h"
#include <new>

void Application::OnCommand(HWND window, int command)
{
    switch (command)
    {
    case IDM_POINT:
        editor.Start(window, new PointShape);
        break;
    case IDM_LINE:
        editor.Start(window, new LineShape);
        break;
    case IDM_RECT:
        editor.Start(window, new RectShape);
        break;
    case IDM_ELLIPSE:
        editor.Start(window, new EllipseShape);
        break;
    case IDM_LINE_OO:
        editor.Start(window, new LineOOShape);
        break;
    case IDM_CUBE:
        editor.Start(window, new CubeShape);
        break;
    case IDM_TABLE:
        if (table.IsOpen())
            table.Close();
        else
        {
            table.Open(
                window, GetModuleHandleW(nullptr),
                [this](int index) { editor.Select(mainWindow, index); },
                [this](int index) {
                    if (index >= 0)
                        editor.Remove(mainWindow,
                                      static_cast<size_t>(index));
                    RefreshTable();
                });
            RefreshTable();
        }
        return;
    case IDM_SAVE:
        FileCommand(window, true);
        return;
    case IDM_LOAD:
        FileCommand(window, false);
        return;
    case IDM_CLEAR:
        editor.Clear(window);
        RefreshTable();
        return;
    case IDM_EXIT:
        DestroyWindow(window);
        return;
    case IDM_ABOUT:
        MessageBoxW(window,
                    L"Лабораторна робота 5. Варіант 3.\n"
                    L"Брюховецький Євген Вадимович, ІМ-51.\n\n"
                    L"Прямокутник: між протилежними кутами.\n"
                    L"Еліпс: від центру до кута.\n"
                    L"Escape скасовує незавершену фігуру.",
                    L"Про програму", MB_OK | MB_ICONINFORMATION);
        return;
    default:
        return;
    }
    selected = command;
    toolbar.Select(command);
}

void Application::OnInitMenuPopup(HMENU menu)
{
    for (int id : {IDM_POINT, IDM_LINE, IDM_RECT, IDM_ELLIPSE, IDM_LINE_OO,
                   IDM_CUBE})
        CheckMenuItem(menu, id,
                      MF_BYCOMMAND |
                          (selected == id ? MF_CHECKED : MF_UNCHECKED));
}

LRESULT Application::Handle(HWND window, UINT message, WPARAM wParam,
                            LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
        mainWindow = window;
        if (!toolbar.Create(window, GetModuleHandleW(nullptr), IDB_TOOLS,
                            {{IDM_POINT, L"Крапка"},
                             {IDM_LINE, L"Лінія"},
                             {IDM_RECT, L"Прямокутник"},
                             {IDM_ELLIPSE, L"Еліпс"},
                             {IDM_LINE_OO, L"Лінія з кружечками"},
                             {IDM_CUBE, L"Каркас куба"}}))
            return -1;
        OnCommand(window, IDM_POINT);
        return 0;
    case WM_COMMAND:
        OnCommand(window, LOWORD(wParam));
        return 0;
    case WM_INITMENUPOPUP:
        OnInitMenuPopup(reinterpret_cast<HMENU>(wParam));
        return 0;
    case WM_NOTIFY:
        return toolbar.OnNotify(lParam);
    case WM_SIZE:
        toolbar.Resize();
        InvalidateRect(window, nullptr, FALSE);
        return 0;
    case WM_LBUTTONDOWN:
        editor.OnLBdown(window);
        RefreshTable();
        return 0;
    case WM_LBUTTONUP:
        editor.OnLBup(window);
        RefreshTable();
        return 0;
    case WM_MOUSEMOVE:
        editor.OnMouseMove(window);
        return 0;
    case WM_PAINT:
        editor.OnPaint(window);
        return 0;
    case WM_ERASEBKGND:
    {
        RECT area{};
        GetClientRect(window, &area);
        FillRect(reinterpret_cast<HDC>(wParam), &area,
                 static_cast<HBRUSH>(GetStockObject(WHITE_BRUSH)));
        return 1;
    }
    case WM_CAPTURECHANGED:
    case WM_CANCELMODE:
        editor.Cancel(window);
        return 0;
    case WM_KEYDOWN:
        if (wParam == VK_ESCAPE)
            editor.Cancel(window);
        return 0;
    case WM_DESTROY:
        table.Close();
        editor.Cancel(window);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

LRESULT CALLBACK Application::WindowProc(HWND window, UINT message,
                                         WPARAM wParam, LPARAM lParam)
{
    auto *app = reinterpret_cast<Application *>(
        GetWindowLongPtrW(window, GWLP_USERDATA));
    if (message == WM_NCCREATE)
    {
        app = static_cast<Application *>(
            reinterpret_cast<CREATESTRUCTW *>(lParam)->lpCreateParams);
        SetWindowLongPtrW(window, GWLP_USERDATA,
                          reinterpret_cast<LONG_PTR>(app));
    }
    if (!app)
        return DefWindowProcW(window, message, wParam, lParam);
    try
    {
        return app->Handle(window, message, wParam, lParam);
    }
    catch (const std::bad_alloc &)
    {
        MessageBoxW(window, L"Недостатньо пам'яті.", L"Lab5",
                    MB_OK | MB_ICONERROR);
        return message == WM_CREATE ? -1 : 0;
    }
}

int Application::Run(HINSTANCE instance, int show)
{
    INITCOMMONCONTROLSEX controls{sizeof(controls),
                                  ICC_BAR_CLASSES | ICC_LISTVIEW_CLASSES};
    if (!InitCommonControlsEx(&controls))
        return 1;
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.hInstance = instance;
    wc.lpfnWndProc = WindowProc;
    wc.hCursor = LoadCursorW(nullptr, IDC_CROSS);
    wc.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    wc.lpszClassName = L"Lab5Window";
    wc.lpszMenuName = MAKEINTRESOURCEW(IDR_MENU);
    if (!RegisterClassExW(&wc))
        return 1;
    HWND window = CreateWindowExW(0, wc.lpszClassName, L"Lab5",
                                  WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
                                  CW_USEDEFAULT, CW_USEDEFAULT, 1000, 700,
                                  nullptr, nullptr, instance, this);
    if (!window)
        return 1;
    ShowWindow(window, show);
    MSG message{};
    BOOL status;
    while ((status = GetMessageW(&message, nullptr, 0, 0)) > 0)
    {
        if (table.ProcessMessage(message))
            continue;
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return status == -1 ? 1 : static_cast<int>(message.wParam);
}
