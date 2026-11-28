#include "protocol.h"
#include <algorithm>
#include <filesystem>
#include <locale>
#include <sstream>

class Manager
{
    Parameters parameters{20, -10, 10};
    HWND window = nullptr;
    ULONGLONG started = 0;
    bool busy = false;
    std::wstring status = L"Файл - Створити вектор: введіть n, Min і Max.";
    static INT_PTR CALLBACK DialogProc(HWND dialog, UINT message,
                                       WPARAM wParam, LPARAM lParam)
    {
        auto *p = reinterpret_cast<Parameters *>(
            GetWindowLongPtrW(dialog, DWLP_USER));
        if (message == WM_INITDIALOG)
        {
            p = reinterpret_cast<Parameters *>(lParam);
            SetWindowLongPtrW(dialog, DWLP_USER, lParam);
            SetDlgItemInt(dialog, 201, static_cast<UINT>(p->count), FALSE);
            SetDlgItemTextW(dialog, 202,
                            std::to_wstring(p->minimum).c_str());
            SetDlgItemTextW(dialog, 203,
                            std::to_wstring(p->maximum).c_str());
            return TRUE;
        }
        if (message == WM_COMMAND && LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(dialog, IDCANCEL);
            return TRUE;
        }
        if (message == WM_COMMAND && LOWORD(wParam) == IDOK && p)
        {
            wchar_t a[80]{}, b[80]{}, c[80]{};
            GetDlgItemTextW(dialog, 201, a, 80);
            GetDlgItemTextW(dialog, 202, b, 80);
            GetDlgItemTextW(dialog, 203, c, 80);
            Parameters next{};
            if (!ParseParameters(a, b, c, next))
            {
                MessageBoxW(dialog,
                            L"Потрібне ціле n від 1 до 500, скінченні Min "
                            L"і Max у межах [-1e9; 1e9], Min <= Max.",
                            L"Перевірте параметри", MB_OK | MB_ICONWARNING);
                return TRUE;
            }
            *p = next;
            EndDialog(dialog, IDOK);
            return TRUE;
        }
        return FALSE;
    }
    bool Launch(const wchar_t *className, const wchar_t *file)
    {
        if (FindWindowW(className, nullptr))
            return true;
        wchar_t executable[32768]{};
        DWORD length = GetModuleFileNameW(nullptr, executable, 32768);
        if (!length || length >= 32768)
            return false;
        std::filesystem::path path =
            std::filesystem::path(executable).parent_path() / file;
        std::wstring command = L"\"" + path.wstring() + L"\"";
        STARTUPINFOW startup{};
        startup.cb = sizeof(startup);
        PROCESS_INFORMATION process{};
        if (!CreateProcessW(path.c_str(), command.data(), nullptr, nullptr,
                            FALSE, 0, nullptr, path.parent_path().c_str(),
                            &startup, &process))
            return false;
        CloseHandle(process.hThread);
        CloseHandle(process.hProcess);
        return true;
    }
    void Finish(const wchar_t *text)
    {
        KillTimer(window, 1);
        busy = false;
        status = text;
        InvalidateRect(window, nullptr, TRUE);
    }
    void Tick()
    {
        HWND second = FindWindowW(OBJECT2_CLASS, nullptr),
             third = FindWindowW(OBJECT3_CLASS, nullptr);
        if (!second || !third)
        {
            if (GetTickCount64() - started > 10000)
                Finish(L"Програми не відповіли протягом 10 секунд. "
                       L"Спробуйте ще раз.");
            return;
        }
        KillTimer(window, 1);
        COPYDATASTRUCT data{PARAMETERS_ID, sizeof(parameters), &parameters};
        if (!SendRequest(second, WM_COPYDATA,
                         reinterpret_cast<WPARAM>(window),
                         reinterpret_cast<LPARAM>(&data)))
        {
            Finish(L"Object2 не зміг створити вектор або відкрити буфер "
                   L"обміну. Повторіть спробу.");
            return;
        }
        if (!SendRequest(third, READ_VECTOR, 0, 0))
        {
            Finish(L"Object3 не зміг прочитати вектор. Повторіть спробу.");
            return;
        }
        RECT desktop{};
        SystemParametersInfoW(SPI_GETWORKAREA, 0, &desktop, 0);
        int width = desktop.right - desktop.left,
            height = desktop.bottom - desktop.top;
        int header = std::min(190, height / 3);
        ShowWindow(second, SW_RESTORE);
        ShowWindow(third, SW_RESTORE);
        MoveWindow(window, desktop.left, desktop.top, width, header, TRUE);
        MoveWindow(second, desktop.left, desktop.top + header, width / 2,
                   height - header, TRUE);
        MoveWindow(third, desktop.left + width / 2, desktop.top + header,
                   width - width / 2, height - header, TRUE);
        Finish(L"Готово. Ліворуч - вектор, праворуч - графік. Можна "
               L"створити наступний вектор.");
        SetForegroundWindow(window);
    }
    LRESULT Handle(UINT message, WPARAM wParam, LPARAM lParam)
    {
        switch (message)
        {
        case WM_CREATE: {
            HMENU menu = CreateMenu(), file = CreatePopupMenu();
            AppendMenuW(file, MF_STRING, 1, L"Створити вектор...");
            AppendMenuW(file, MF_STRING, 2, L"Вихід");
            AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(file),
                        L"Файл");
            SetMenu(window, menu);
            return 0;
        }
        case WM_COMMAND:
            if (LOWORD(wParam) == 2)
                DestroyWindow(window);
            else if (LOWORD(wParam) == 1 && !busy &&
                     DialogBoxParamW(
                         GetModuleHandleW(nullptr), MAKEINTRESOURCEW(101),
                         window, DialogProc,
                         reinterpret_cast<LPARAM>(&parameters)) == IDOK)
            {
                if (!Launch(OBJECT2_CLASS, L"Object2.exe") ||
                    !Launch(OBJECT3_CLASS, L"Object3.exe"))
                {
                    Finish(L"Не вдалося запустити програми. Усі три EXE "
                           L"мають бути в одній папці.");
                    return 0;
                }
                busy = true;
                started = GetTickCount64();
                status = L"Запуск компонентів...";
                InvalidateRect(window, nullptr, TRUE);
                SetTimer(window, 1, 100, nullptr);
            }
            return 0;
        case WM_TIMER:
            if (wParam == 1)
                Tick();
            return 0;
        case WM_PAINT: {
            PAINTSTRUCT paint{};
            HDC dc = BeginPaint(window, &paint);
            RECT area{};
            GetClientRect(window, &area);
            InflateRect(&area, -15, -15);
            auto font = SelectObject(dc, GetStockObject(DEFAULT_GUI_FONT));
            DrawTextW(dc, status.c_str(), -1, &area, DT_WORDBREAK);
            SelectObject(dc, font);
            EndPaint(window, &paint);
            return 0;
        }
        case WM_DESTROY:
            KillTimer(window, 1);
            for (const wchar_t *name : {OBJECT2_CLASS, OBJECT3_CLASS})
                if (HWND child = FindWindowW(name, nullptr))
                    PostMessageW(child, WM_CLOSE, 0, 0);
            PostQuitMessage(0);
            return 0;
        }
        return DefWindowProcW(window, message, wParam, lParam);
    }

  public:
    static LRESULT CALLBACK WindowProc(HWND window, UINT message,
                                       WPARAM wParam, LPARAM lParam)
    {
        auto *self = reinterpret_cast<Manager *>(
            GetWindowLongPtrW(window, GWLP_USERDATA));
        if (message == WM_NCCREATE)
        {
            self = static_cast<Manager *>(
                reinterpret_cast<CREATESTRUCTW *>(lParam)->lpCreateParams);
            self->window = window;
            SetWindowLongPtrW(window, GWLP_USERDATA,
                              reinterpret_cast<LONG_PTR>(self));
        }
        try
        {
            return self ? self->Handle(message, wParam, lParam)
                        : DefWindowProcW(window, message, wParam, lParam);
        }
        catch (...)
        {
            if (self)
                self->Finish(
                    L"Недостатньо ресурсів для виконання операції.");
            return 0;
        }
    }
};
int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show)
{
    if (HWND existing = FindWindowW(MANAGER_CLASS, nullptr))
    {
        SetForegroundWindow(existing);
        return 0;
    }
    Manager manager;
    HWND window = MakeWindow(instance, MANAGER_CLASS, L"Lab6 - Менеджер",
                             Manager::WindowProc, &manager);
    if (!window)
        return 1;
    ShowWindow(window, show);
    return MessageLoop();
}
