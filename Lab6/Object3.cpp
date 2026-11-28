#include "protocol.h"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>

class Plot
{
    std::vector<double> values;
    static void Label(HDC dc, int x, int y, double value)
    {
        std::wostringstream stream;
        stream << std::setprecision(5) << value;
        std::wstring text = stream.str();
        TextOutW(dc, x, y, text.c_str(), static_cast<int>(text.size()));
    }
    void Paint(HWND window)
    {
        PAINTSTRUCT paint{};
        HDC dc = BeginPaint(window, &paint);
        RECT area{};
        GetClientRect(window, &area);
        auto font = SelectObject(dc, GetStockObject(DEFAULT_GUI_FONT));
        SetBkMode(dc, TRANSPARENT);
        if (values.empty())
        {
            const wchar_t text[] = L"Очікування вектора з буфера обміну";
            TextOutW(dc, 20, 20, text,
                     static_cast<int>(std::size(text) - 1));
        }
        else if (area.right > 160 && area.bottom > 140)
        {
            auto range = std::minmax_element(values.begin(), values.end());
            double low = *range.first, high = *range.second;
            double padding = high == low
                                 ? std::max(1.0, std::abs(high) * 0.1)
                                 : (high - low) * 0.1;
            low -= padding;
            high += padding;
            const int left = 90, top = 35, right = area.right - 30,
                      bottom = area.bottom - 65;
            auto x = [&](size_t index) {
                return left +
                       static_cast<int>(
                           (right - left) * static_cast<double>(index) /
                           std::max(size_t{1}, values.size() - 1));
            };
            auto y = [&](double value) {
                return bottom -
                       static_cast<int>((bottom - top) * (value - low) /
                                        (high - low));
            };
            HPEN grid = CreatePen(PS_DOT, 1, RGB(210, 210, 210));
            auto oldPen = SelectObject(dc, grid);
            for (int i = 0; i <= 5; ++i)
            {
                double value = low + (high - low) * i / 5;
                int py = y(value);
                MoveToEx(dc, left, py, nullptr);
                LineTo(dc, right, py);
                Label(dc, 5, py - 7, value);
            }
            SelectObject(dc, GetStockObject(BLACK_PEN));
            MoveToEx(dc, left, top, nullptr);
            LineTo(dc, left, bottom);
            LineTo(dc, right, bottom);
            if (low < 0 && high > 0)
            {
                MoveToEx(dc, left, y(0), nullptr);
                LineTo(dc, right, y(0));
            }
            const size_t ticks = std::min(size_t{6}, values.size());
            for (size_t i = 0; i < ticks; ++i)
            {
                size_t index =
                    ticks == 1 ? 0 : i * (values.size() - 1) / (ticks - 1);
                MoveToEx(dc, x(index), bottom, nullptr);
                LineTo(dc, x(index), bottom + 4);
                Label(dc, x(index) - 5, bottom + 8,
                      static_cast<double>(index));
            }
            TextOutW(dc, right - 80, bottom + 33, L"x (індекс)", 10);
            TextOutW(dc, left - 15, 10, L"y", 1);
            HPEN line = CreatePen(PS_SOLID, 2, RGB(25, 90, 180));
            SelectObject(dc, line);
            for (size_t i = 0; i < values.size(); ++i)
            {
                if (i == 0)
                    MoveToEx(dc, x(i), y(values[i]), nullptr);
                else
                    LineTo(dc, x(i), y(values[i]));
            }
            auto brush = SelectObject(dc, GetStockObject(BLACK_BRUSH));
            for (size_t i = 0; i < values.size(); ++i)
                Ellipse(dc, x(i) - 2, y(values[i]) - 2, x(i) + 3,
                        y(values[i]) + 3);
            SelectObject(dc, brush);
            SelectObject(dc, oldPen);
            DeleteObject(line);
            DeleteObject(grid);
        }
        SelectObject(dc, font);
        EndPaint(window, &paint);
    }

  public:
    static LRESULT CALLBACK WindowProc(HWND window, UINT message,
                                       WPARAM wParam, LPARAM lParam)
    {
        auto *self = reinterpret_cast<Plot *>(
            GetWindowLongPtrW(window, GWLP_USERDATA));
        if (message == WM_NCCREATE)
        {
            self = static_cast<Plot *>(
                reinterpret_cast<CREATESTRUCTW *>(lParam)->lpCreateParams);
            SetWindowLongPtrW(window, GWLP_USERDATA,
                              reinterpret_cast<LONG_PTR>(self));
        }
        if (self)
        {
            try
            {
                if (message == READ_VECTOR)
                {
                    if (!ReadVector(window, self->values))
                        return 0;
                    InvalidateRect(window, nullptr, TRUE);
                    return 1;
                }
                if (message == WM_PAINT)
                {
                    self->Paint(window);
                    return 0;
                }
                if (message == WM_SIZE)
                {
                    InvalidateRect(window, nullptr, TRUE);
                    return 0;
                }
                if (message == WM_DESTROY)
                {
                    PostQuitMessage(0);
                    return 0;
                }
            }
            catch (...)
            {
                return 0;
            }
        }
        return DefWindowProcW(window, message, wParam, lParam);
    }
};
int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show)
{
    HANDLE mutex =
        CreateMutexW(nullptr, FALSE, L"Local\\IM51_Lab6_Object3");
    if (!mutex)
        return 1;
    if (GetLastError() == ERROR_ALREADY_EXISTS)
    {
        CloseHandle(mutex);
        return 0;
    }
    Plot plot;
    HWND window =
        MakeWindow(instance, OBJECT3_CLASS, L"Object3 - Графік y = f(x)",
                   Plot::WindowProc, &plot);
    int result = 1;
    if (window)
    {
        ShowWindow(window, show);
        result = MessageLoop();
    }
    CloseHandle(mutex);
    return result;
}
