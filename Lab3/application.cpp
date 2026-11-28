#include "application.h"
#include "resource.h"
#include <new>

void Application::OnCommand(HWND window, int command)
{
    switch (command)
    {
    case IDM_POINT:
        editor.StartPointEditor(window);
        break;
    case IDM_LINE:
        editor.StartLineEditor(window);
        break;
    case IDM_RECT:
        editor.StartRectEditor(window);
        break;
    case IDM_ELLIPSE:
        editor.StartEllipseEditor(window);
        break;
    case IDM_CLEAR:
        editor.Clear(window);
        return;
    case IDM_EXIT:
        DestroyWindow(window);
        return;
    case IDM_ABOUT:
        MessageBoxW(window,
                    L"Лабораторна робота 3. Ж = 4.\n"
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
    CheckMenuRadioItem(menu, IDM_POINT, IDM_ELLIPSE, selected,
                       MF_BYCOMMAND);
}

LRESULT Application::Handle(HWND window, UINT message, WPARAM wParam,
                            LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
        if (!toolbar.Create(window, GetModuleHandleW(nullptr), IDB_TOOLS,
                            {{IDM_POINT, L"Крапка"},
                             {IDM_LINE, L"Лінія"},
                             {IDM_RECT, L"Прямокутник"},
                             {IDM_ELLIPSE, L"Еліпс"}}))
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
        return 0;
    case WM_LBUTTONUP:
        editor.OnLBup(window);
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
        MessageBoxW(window, L"Недостатньо пам'яті.", L"Lab3",
                    MB_OK | MB_ICONERROR);
        return message == WM_CREATE ? -1 : 0;
    }
}

int Application::Run(HINSTANCE instance, int show)
{
    INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_BAR_CLASSES};
    if (!InitCommonControlsEx(&controls))
        return 1;
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.hInstance = instance;
    wc.lpfnWndProc = WindowProc;
    wc.hCursor = LoadCursorW(nullptr, IDC_CROSS);
    wc.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    wc.lpszClassName = L"Lab3Window";
    wc.lpszMenuName = MAKEINTRESOURCEW(IDR_MENU);
    if (!RegisterClassExW(&wc))
        return 1;
    HWND window = CreateWindowExW(0, wc.lpszClassName, L"Lab3",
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
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return status == -1 ? 1 : static_cast<int>(message.wParam);
}
