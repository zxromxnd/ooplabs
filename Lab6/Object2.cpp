#include "protocol.h"
#include <algorithm>
#include <iomanip>
#include <random>
#include <sstream>

class Generator
{
    std::vector<double> values;
    int scroll = 0;
    void UpdateScroll(HWND window)
    {
        RECT area{};
        GetClientRect(window, &area);
        SCROLLINFO info{sizeof(info), SIF_RANGE | SIF_PAGE | SIF_POS};
        info.nMax =
            std::max(0, static_cast<int>((values.size() + 3) / 4) - 1);
        info.nPage =
            static_cast<UINT>(std::max(1L, (area.bottom - 48) / 25));
        info.nPos = scroll;
        SetScrollInfo(window, SB_VERT, &info, TRUE);
        scroll = GetScrollPos(window, SB_VERT);
    }
    LRESULT Handle(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
    {
        switch (message)
        {
        case WM_COPYDATA: {
            auto *data = reinterpret_cast<COPYDATASTRUCT *>(lParam);
            if (!data || data->dwData != PARAMETERS_ID ||
                data->cbData != sizeof(Parameters) || !data->lpData)
                return 0;
            Parameters p = *static_cast<const Parameters *>(data->lpData);
            if (!Valid(p))
                return 0;
            std::mt19937_64 engine(std::random_device{}());
            std::uniform_real_distribution<double> distribution(p.minimum,
                                                                p.maximum);
            std::vector<double> next(static_cast<size_t>(p.count));
            for (auto &value : next)
                value = p.minimum == p.maximum ? p.minimum
                                               : distribution(engine);
            if (!WriteVector(window, next))
                return 0;
            values = std::move(next);
            scroll = 0;
            UpdateScroll(window);
            InvalidateRect(window, nullptr, TRUE);
            return 1;
        }
        case WM_SIZE:
            UpdateScroll(window);
            InvalidateRect(window, nullptr, TRUE);
            return 0;
        case WM_VSCROLL: {
            SCROLLINFO info{sizeof(info), SIF_ALL};
            GetScrollInfo(window, SB_VERT, &info);
            switch (LOWORD(wParam))
            {
            case SB_LINEUP:
                --scroll;
                break;
            case SB_LINEDOWN:
                ++scroll;
                break;
            case SB_PAGEUP:
                scroll -= static_cast<int>(info.nPage);
                break;
            case SB_PAGEDOWN:
                scroll += static_cast<int>(info.nPage);
                break;
            case SB_THUMBTRACK:
                scroll = info.nTrackPos;
                break;
            }
            scroll = std::max(0, scroll);
            UpdateScroll(window);
            InvalidateRect(window, nullptr, TRUE);
            return 0;
        }
        case WM_PAINT: {
            PAINTSTRUCT paint{};
            HDC dc = BeginPaint(window, &paint);
            auto font = SelectObject(dc, GetStockObject(DEFAULT_GUI_FONT));
            SetBkMode(dc, TRANSPARENT);
            RECT area{};
            GetClientRect(window, &area);
            std::wstring title = values.empty()
                                     ? L"Очікування параметрів від Lab6"
                                     : L"Вектор double, n = " +
                                           std::to_wstring(values.size());
            TextOutW(dc, 12, 12, title.c_str(),
                     static_cast<int>(title.size()));
            const int width = std::max(110L, (area.right - 24) / 4);
            for (size_t i = 0; i < values.size(); ++i)
            {
                int row = static_cast<int>(i / 4) - scroll;
                if (row < 0 || 45 + row * 25 > area.bottom)
                    continue;
                std::wostringstream text;
                text << i << L": " << std::setprecision(6) << values[i];
                RECT cell{12 + static_cast<LONG>(i % 4) * width,
                          45 + row * 25,
                          12 + static_cast<LONG>(i % 4 + 1) * width,
                          70 + row * 25};
                std::wstring value = text.str();
                DrawTextW(dc, value.c_str(), -1, &cell,
                          DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);
            }
            SelectObject(dc, font);
            EndPaint(window, &paint);
            return 0;
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        }
        return DefWindowProcW(window, message, wParam, lParam);
    }

  public:
    static LRESULT CALLBACK WindowProc(HWND window, UINT message,
                                       WPARAM wParam, LPARAM lParam)
    {
        auto *self = reinterpret_cast<Generator *>(
            GetWindowLongPtrW(window, GWLP_USERDATA));
        if (message == WM_NCCREATE)
        {
            self = static_cast<Generator *>(
                reinterpret_cast<CREATESTRUCTW *>(lParam)->lpCreateParams);
            SetWindowLongPtrW(window, GWLP_USERDATA,
                              reinterpret_cast<LONG_PTR>(self));
        }
        try
        {
            return self ? self->Handle(window, message, wParam, lParam)
                        : DefWindowProcW(window, message, wParam, lParam);
        }
        catch (...)
        {
            return 0;
        }
    }
};
int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show)
{
    HANDLE mutex =
        CreateMutexW(nullptr, FALSE, L"Local\\IM51_Lab6_Object2");
    if (!mutex)
        return 1;
    if (GetLastError() == ERROR_ALREADY_EXISTS)
    {
        CloseHandle(mutex);
        return 0;
    }
    Generator generator;
    HWND window =
        MakeWindow(instance, OBJECT2_CLASS, L"Object2 - Числовий вектор",
                   Generator::WindowProc, &generator,
                   WS_OVERLAPPEDWINDOW | WS_VSCROLL);
    int result = 1;
    if (window)
    {
        ShowWindow(window, show);
        result = MessageLoop();
    }
    CloseHandle(mutex);
    return result;
}
