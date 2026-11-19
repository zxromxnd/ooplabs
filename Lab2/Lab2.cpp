#include "framework.h"
#include "resource.h"
#include "shape_editor.h"
#include <new>

static LRESULT CALLBACK WndProc(HWND window, UINT message, WPARAM wParam,
                                LPARAM lParam)
{
    auto *editor = reinterpret_cast<ShapeObjectsEditor *>(
        GetWindowLongPtrW(window, GWLP_USERDATA));
    if (message == WM_NCCREATE)
    {
        const auto *data = reinterpret_cast<CREATESTRUCTW *>(lParam);
        editor = static_cast<ShapeObjectsEditor *>(data->lpCreateParams);
        SetWindowLongPtrW(window, GWLP_USERDATA,
                          reinterpret_cast<LONG_PTR>(editor));
    }
    if (!editor)
        return DefWindowProcW(window, message, wParam, lParam);
    try
    {
        switch (message)
        {
        case WM_CREATE:
            editor->StartPointEditor(window);
            return 0;
        case WM_LBUTTONDOWN:
            editor->OnLBdown(window);
            return 0;
        case WM_LBUTTONUP:
            editor->OnLBup(window);
            return 0;
        case WM_MOUSEMOVE:
            editor->OnMouseMove(window);
            return 0;
        case WM_PAINT:
            editor->OnPaint(window);
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_CAPTURECHANGED:
        case WM_CANCELMODE:
            editor->Cancel(window);
            return 0;
        case WM_KEYDOWN:
            if (wParam == VK_ESCAPE)
                editor->Cancel(window);
            return 0;
        case WM_COMMAND:
            switch (LOWORD(wParam))
            {
            case IDM_POINT:
                editor->StartPointEditor(window);
                break;
            case IDM_LINE:
                editor->StartLineEditor(window);
                break;
            case IDM_RECT:
                editor->StartRectEditor(window);
                break;
            case IDM_ELLIPSE:
                editor->StartEllipseEditor(window);
                break;
            case IDM_CLEAR:
                editor->Clear(window);
                break;
            case IDM_EXIT:
                DestroyWindow(window);
                break;
            case IDM_ABOUT:
                MessageBoxW(
                    window,
                    L"Лабораторна робота 2. Варіант 3.\n"
                    L"Брюховецький Євген Вадимович, ІМ-51.\n\n"
                    L"Крапка: клацніть лівою кнопкою миші.\n"
                    L"Інші фігури: натисніть, перетягніть і відпустіть.\n"
                    L"Прямокутник: від центру до кута.\n"
                    L"Еліпс: між протилежними кутами.\n"
                    L"Escape скасовує незавершену фігуру.",
                    L"Про програму", MB_OK | MB_ICONINFORMATION);
                break;
            }
            return 0;
        case WM_DESTROY:
            editor->Cancel(window);
            PostQuitMessage(0);
            return 0;
        }
    }
    catch (const std::bad_alloc &)
    {
        MessageBoxW(window, L"Недостатньо пам'яті.", L"Lab2",
                    MB_OK | MB_ICONERROR);
        if (message == WM_CREATE)
            return -1;
        return 0;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show)
{
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WndProc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursorW(nullptr, IDC_CROSS);
    wc.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    wc.lpszMenuName = MAKEINTRESOURCEW(IDR_MENU);
    wc.lpszClassName = L"Lab2Window";
    if (!RegisterClassExW(&wc))
        return 1;
    try
    {
        ShapeObjectsEditor editor;
        HWND window = CreateWindowExW(0, wc.lpszClassName, L"Lab2",
                                      WS_OVERLAPPEDWINDOW, CW_USEDEFAULT,
                                      CW_USEDEFAULT, 1000, 700, nullptr,
                                      nullptr, instance, &editor);
        if (!window)
            return 1;
        ShowWindow(window, show);
        UpdateWindow(window);
        MSG message{};
        BOOL status;
        while ((status = GetMessageW(&message, nullptr, 0, 0)) > 0)
        {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
        return status == -1 ? 1 : static_cast<int>(message.wParam);
    }
    catch (const std::bad_alloc &)
    {
        MessageBoxW(nullptr, L"Недостатньо пам'яті для редактора.", L"Lab2",
                    MB_OK | MB_ICONERROR);
        return 1;
    }
}
