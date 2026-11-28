#include "TableView.h"
#include <commdlg.h>
#include <stdexcept>

class Application
{
    TableViewClass table;
    std::filesystem::path currentPath;
    enum
    {
        Open = 1,
        Save,
        SaveAs,
        Exit,
        About
    };

    bool FileName(HWND window, bool saving, std::filesystem::path &path)
    {
        wchar_t name[32768]{};
        OPENFILENAMEW dialog{};
        dialog.lStructSize = sizeof(dialog);
        dialog.hwndOwner = window;
        dialog.lpstrFilter =
            L"Таблиці (*.txt;*.tsv)\0*.txt;*.tsv\0Усі файли\0*.*\0";
        dialog.lpstrFile = name;
        dialog.nMaxFile = 32768;
        dialog.lpstrDefExt = L"txt";
        dialog.Flags = OFN_NOCHANGEDIR | OFN_PATHMUSTEXIST |
                       (saving ? OFN_OVERWRITEPROMPT : OFN_FILEMUSTEXIST);
        if (!(saving ? GetSaveFileNameW(&dialog)
                     : GetOpenFileNameW(&dialog)))
            return false;
        path = name;
        return true;
    }
    bool SaveTable(HWND window, bool newName)
    {
        if (!table.HasTable())
            return false;
        auto path = currentPath;
        if ((newName || path.empty()) && !FileName(window, true, path))
            return false;
        table.Save(path);
        currentPath = path;
        SetWindowTextW(window,
                       (L"Таблиці - " + path.filename().wstring()).c_str());
        return true;
    }
    bool MayDiscard(HWND window)
    {
        table.FinishEdit(true);
        if (!table.Changed())
            return true;
        int answer = MessageBoxW(window, L"Зберегти зміни таблиці?", L"РГР",
                                 MB_YESNOCANCEL | MB_ICONQUESTION);
        return answer == IDNO ||
               (answer == IDYES && SaveTable(window, false));
    }
    LRESULT Handle(HWND window, UINT message, WPARAM key, LPARAM param)
    {
        switch (message)
        {
        case WM_CREATE:
            return table.Create(window, GetModuleHandleW(nullptr)) ? 0 : -1;
        case WM_SIZE:
            table.Resize(LOWORD(param), HIWORD(param));
            return 0;
        case WM_NOTIFY:
            return table.Notify(param);
        case WM_INITMENUPOPUP:
            for (int id : {Save, SaveAs})
                EnableMenuItem(
                    GetMenu(window), id,
                    MF_BYCOMMAND |
                        (table.HasTable() ? MF_ENABLED : MF_GRAYED));
            return 0;
        case WM_COMMAND:
            switch (LOWORD(key))
            {
            case Open:
                if (MayDiscard(window))
                {
                    std::filesystem::path path;
                    if (FileName(window, false, path))
                    {
                        table.Open(path);
                        currentPath = path;
                        SetWindowTextW(window, (L"Таблиці - " +
                                                path.filename().wstring())
                                                   .c_str());
                    }
                }
                break;
            case Save:
                SaveTable(window, false);
                break;
            case SaveAs:
                SaveTable(window, true);
                break;
            case Exit:
                SendMessageW(window, WM_CLOSE, 0, 0);
                break;
            case About:
                MessageBoxW(
                    window,
                    L"РГР. Варіант 3. Брюховецький Євген, ІМ-51.\n\n"
                    L"Файл: текст UTF-8, стовпчики розділені табуляціями.\n"
                    L"Перший рядок містить назви стовпчиків.\n"
                    L"Правий клік по заголовку: зростання, спадання, "
                    L"початковий порядок.\n"
                    L"Подвійний лівий клік: редагування комірки. Enter - "
                    L"прийняти, Escape - скасувати.\n"
                    L"Номери рядків автоматичні. Зберігається поточний "
                    L"порядок показу.",
                    L"Про програму", MB_OK | MB_ICONINFORMATION);
                break;
            }
            return 0;
        case WM_CLOSE:
            if (MayDiscard(window))
                DestroyWindow(window);
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        }
        return DefWindowProcW(window, message, key, param);
    }
    static LRESULT CALLBACK WindowProc(HWND window, UINT message,
                                       WPARAM key, LPARAM param)
    {
        auto *app = reinterpret_cast<Application *>(
            GetWindowLongPtrW(window, GWLP_USERDATA));
        if (message == WM_NCCREATE)
        {
            app = static_cast<Application *>(
                reinterpret_cast<CREATESTRUCTW *>(param)->lpCreateParams);
            SetWindowLongPtrW(window, GWLP_USERDATA,
                              reinterpret_cast<LONG_PTR>(app));
        }
        try
        {
            if (app)
                return app->Handle(window, message, key, param);
        }
        catch (const std::exception &)
        {
            MessageBoxW(window,
                        L"Операцію не виконано. Перевірте доступ до файлу, "
                        L"UTF-8, назви стовпчиків і кількість полів.\n"
                        L"Межі: 10 МБ, 100 стовпчиків, 10000 рядків, 4096 "
                        L"символів у комірці.",
                        L"Помилка", MB_OK | MB_ICONERROR);
            return message == WM_CREATE ? -1 : 0;
        }
        return DefWindowProcW(window, message, key, param);
    }

  public:
    int Run(HINSTANCE instance, int show)
    {
        INITCOMMONCONTROLSEX controls{sizeof(controls),
                                      ICC_LISTVIEW_CLASSES};
        if (!InitCommonControlsEx(&controls))
            return 1;
        WNDCLASSW wc{};
        wc.hInstance = instance;
        wc.lpfnWndProc = WindowProc;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
        wc.lpszClassName = L"RGRTableWindowIM51";
        if (!RegisterClassW(&wc))
            return 1;
        HMENU menu = CreateMenu(), file = CreatePopupMenu();
        AppendMenuW(file, MF_STRING, Open, L"Відкрити...");
        AppendMenuW(file, MF_STRING, Save, L"Записати");
        AppendMenuW(file, MF_STRING, SaveAs, L"Записати як...");
        AppendMenuW(file, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(file, MF_STRING, Exit, L"Вихід");
        AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(file),
                    L"Файл");
        AppendMenuW(menu, MF_STRING, About, L"Довідка");
        HWND window = CreateWindowW(
            wc.lpszClassName, L"Таблиці - РГР, варіант 3",
            WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, CW_USEDEFAULT,
            CW_USEDEFAULT, 1000, 650, nullptr, menu, instance, this);
        if (!window)
        {
            DestroyMenu(menu);
            return 1;
        }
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
};
int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show)
{
    Application application;
    return application.Run(instance, show);
}
