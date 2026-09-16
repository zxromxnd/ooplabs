#include "framework.h"
#include "Lab1.rh"
#include "module1.h"
#include "module2.h"

static std::wstring selectedGroup;
static std::wstring enteredText;

static void OnCommand(HWND window, int command)
{
    int result = 0;
    switch (command)
    {
    case IDM_WORK1:
        result = Func_MOD1(window, selectedGroup);
        break;
    case IDM_WORK2:
        result = Func_MOD2(window, enteredText);
        break;
    case IDM_EXIT:
        DestroyWindow(window);
        return;
    default:
        return;
    }
    if (result == 1)
        InvalidateRect(window, nullptr, TRUE);
    else if (result == -1)
        MessageBoxW(window, L"Не вдалося створити вікно діалогу.",
                    L"Помилка", MB_OK | MB_ICONERROR);
}

static void OnPaint(HWND window)
{
    PAINTSTRUCT ps{};
    HDC dc = BeginPaint(window, &ps);
    HGDIOBJ previousFont =
        SelectObject(dc, GetStockObject(DEFAULT_GUI_FONT));
    SetBkMode(dc, TRANSPARENT);
    const std::wstring heading =
        L"Лабораторна робота №1. Номер у журналі: 3. Варіанти: 3 та 0.";
    const std::wstring groupLine =
        L"Робота1 - обрана група: " + selectedGroup;
    const std::wstring textLine =
        L"Робота2 - введений текст: " + enteredText;
    TextOutW(dc, 20, 24, heading.c_str(), static_cast<int>(heading.size()));
    TextOutW(dc, 20, 64, groupLine.c_str(),
             static_cast<int>(groupLine.size()));
    TextOutW(dc, 20, 100, textLine.c_str(),
             static_cast<int>(textLine.size()));
    SelectObject(dc, previousFont);
    EndPaint(window, &ps);
}

static LRESULT CALLBACK WndProc(HWND window, UINT message, WPARAM wParam,
                                LPARAM lParam)
{
    switch (message)
    {
    case WM_COMMAND:
        OnCommand(window, LOWORD(wParam));
        return 0;
    case WM_PAINT:
        OnPaint(window);
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    default:
        return DefWindowProcW(window, message, wParam, lParam);
    }
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int showCommand)
{
    const wchar_t className[] = L"Lab1MainWindow";
    WNDCLASSEXW windowClass{};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = WndProc;
    windowClass.hInstance = instance;
    windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    windowClass.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    windowClass.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    windowClass.lpszMenuName = MAKEINTRESOURCEW(IDR_MAIN_MENU);
    windowClass.lpszClassName = className;
    if (!RegisterClassExW(&windowClass))
        return 1;

    HWND window =
        CreateWindowExW(0, className, L"Lab1 - модульна програма C++",
                        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
                        850, 320, nullptr, nullptr, instance, nullptr);
    if (!window)
        return 1;
    ShowWindow(window, showCommand);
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
