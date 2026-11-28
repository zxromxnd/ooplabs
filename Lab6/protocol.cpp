#include "protocol.h"
#include <cmath>
#include <cstring>
#include <iomanip>
#include <locale>
#include <sstream>

bool Valid(const Parameters &p)
{
    return p.count >= 1 && p.count <= 500 && std::isfinite(p.minimum) &&
           std::isfinite(p.maximum) && p.minimum <= p.maximum &&
           p.minimum >= -1e9 && p.maximum <= 1e9;
}
bool ParseParameters(const wchar_t *count, const wchar_t *minimum,
                     const wchar_t *maximum, Parameters &result)
{
    auto parse = [](const wchar_t *text, auto &value) {
        std::wistringstream input(text);
        input.imbue(std::locale::classic());
        std::wstring extra;
        return static_cast<bool>(input >> value) && !(input >> extra);
    };
    Parameters next{};
    if (!parse(count, next.count) || !parse(minimum, next.minimum) ||
        !parse(maximum, next.maximum) || !Valid(next))
        return false;
    result = next;
    return true;
}
bool WriteVector(HWND owner, const std::vector<double> &values)
{
    std::wostringstream stream;
    stream.imbue(std::locale::classic());
    stream << L"LAB6_VECTOR_3\n"
           << values.size() << L'\n' << std::setprecision(17);
    for (double value : values)
        stream << value << L'\n';
    const std::wstring text = stream.str();
    const size_t bytes = (text.size() + 1) * sizeof(wchar_t);
    HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (!memory)
        return false;
    void *data = GlobalLock(memory);
    if (!data)
    {
        GlobalFree(memory);
        return false;
    }
    std::memcpy(data, text.c_str(), bytes);
    GlobalUnlock(memory);
    if (!OpenClipboard(owner))
    {
        GlobalFree(memory);
        return false;
    }
    bool result =
        EmptyClipboard() && SetClipboardData(CF_UNICODETEXT, memory);
    CloseClipboard();
    if (!result)
        GlobalFree(memory);
    return result;
}
bool ReadVector(HWND owner, std::vector<double> &values)
{
    if (!OpenClipboard(owner))
        return false;
    HANDLE memory = GetClipboardData(CF_UNICODETEXT);
    const size_t size = memory ? GlobalSize(memory) / sizeof(wchar_t) : 0;
    const auto *data =
        memory ? static_cast<const wchar_t *>(GlobalLock(memory)) : nullptr;
    std::wstring text;
    if (data && size <= 100000)
    {
        size_t length = 0;
        while (length < size && data[length])
            ++length;
        if (length < size)
            text.assign(data, length);
    }
    if (data)
        GlobalUnlock(memory);
    CloseClipboard();
    std::wistringstream stream(text);
    stream.imbue(std::locale::classic());
    std::wstring header, extra;
    int count = 0;
    if (!(stream >> header >> count) || header != L"LAB6_VECTOR_3" ||
        count < 1 || count > 500)
        return false;
    std::vector<double> next(static_cast<size_t>(count));
    for (double &value : next)
        if (!(stream >> value) || !std::isfinite(value) ||
            std::abs(value) > 1e9)
            return false;
    if (stream >> extra)
        return false;
    values = std::move(next);
    return true;
}
HWND MakeWindow(HINSTANCE instance, const wchar_t *className,
                const wchar_t *title, WNDPROC procedure, void *context,
                DWORD style)
{
    WNDCLASSW wc{};
    wc.hInstance = instance;
    wc.lpfnWndProc = procedure;
    wc.lpszClassName = className;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = static_cast<HBRUSH>(GetStockObject(WHITE_BRUSH));
    if (!RegisterClassW(&wc))
        return nullptr;
    return CreateWindowW(className, title, style, CW_USEDEFAULT,
                         CW_USEDEFAULT, 640, 480, nullptr, nullptr,
                         instance, context);
}
int MessageLoop()
{
    MSG message{};
    BOOL status;
    while ((status = GetMessageW(&message, nullptr, 0, 0)) > 0)
    {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return status < 0 ? 1 : static_cast<int>(message.wParam);
}
bool SendRequest(HWND target, UINT message, WPARAM wParam, LPARAM lParam)
{
    DWORD_PTR result = 0;
    return SendMessageTimeoutW(target, message, wParam, lParam,
                               SMTO_ABORTIFHUNG | SMTO_BLOCK, 3000,
                               &result) &&
           result == 1;
}
