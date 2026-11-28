#include "TableData.h"
#define NOMINMAX
#include <algorithm>
#include <fstream>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <windows.h>

namespace
{
std::vector<std::wstring> Split(const std::wstring &line)
{
    std::vector<std::wstring> result;
    size_t start = 0;
    for (;;)
    {
        size_t end = line.find(L'\t', start);
        result.push_back(line.substr(start, end - start));
        if (end == std::wstring::npos)
            return result;
        start = end + 1;
    }
}
std::wstring Decode(const std::string &bytes)
{
    int count =
        MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, bytes.data(),
                            static_cast<int>(bytes.size()), nullptr, 0);
    if (!count)
        throw std::runtime_error("utf8");
    std::wstring result(count, L'\0');
    MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, bytes.data(),
                        static_cast<int>(bytes.size()), result.data(),
                        count);
    if (result.front() == 0xfeff)
        result.erase(0, 1);
    if (result.find(L'\0') != std::wstring::npos)
        throw std::runtime_error("nul");
    return result;
}
std::string Encode(const std::wstring &value)
{
    int count = WideCharToMultiByte(
        CP_UTF8, WC_ERR_INVALID_CHARS, value.data(),
        static_cast<int>(value.size()), nullptr, 0, nullptr, nullptr);
    if (!count)
        throw std::runtime_error("utf8");
    std::string result(count, '\0');
    WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, value.data(),
                        static_cast<int>(value.size()), result.data(),
                        count, nullptr, nullptr);
    return result;
}
} // namespace

void TableData::Load(const std::filesystem::path &path)
{
    std::ifstream input(path, std::ios::binary | std::ios::ate);
    if (!input || input.tellg() <= 0 || input.tellg() > 10 * 1024 * 1024)
        throw std::runtime_error("file size");
    std::string bytes(static_cast<size_t>(input.tellg()), '\0');
    input.seekg(0);
    if (!input.read(bytes.data(),
                    static_cast<std::streamsize>(bytes.size())))
        throw std::runtime_error("read");
    std::wistringstream lines(Decode(bytes));
    TableData next;
    std::wstring line;
    if (!std::getline(lines, line))
        throw std::runtime_error("header");
    if (!line.empty() && line.back() == L'\r')
        line.pop_back();
    next.headers = Split(line);
    if (next.headers.size() > 100)
        throw std::runtime_error("columns");
    for (const auto &name : next.headers)
        if (name.empty() || name.size() > 4096)
            throw std::runtime_error("header");
    while (std::getline(lines, line))
    {
        if (!line.empty() && line.back() == L'\r')
            line.pop_back();
        auto cells = Split(line);
        if (cells.size() != next.headers.size() ||
            next.rows.size() == 10000)
            throw std::runtime_error("row");
        for (const auto &cell : cells)
            if (cell.size() > 4096 ||
                cell.find(L'\r') != std::wstring::npos)
                throw std::runtime_error("cell");
        next.rows.push_back(std::move(cells));
    }
    next.ApplyOrder();
    *this = std::move(next);
}

void TableData::Save(const std::filesystem::path &path) const
{
    if (headers.empty())
        throw std::runtime_error("no table");
    std::wstring text;
    auto append = [&text](const std::vector<std::wstring> &cells) {
        for (size_t i = 0; i < cells.size(); ++i)
        {
            if (i)
                text += L'\t';
            text += cells[i];
        }
        text += L"\r\n";
    };
    append(headers);
    for (size_t index : order)
        append(rows[index]);
    std::string bytes = Encode(text);
    if (bytes.size() > 10 * 1024 * 1024)
        throw std::runtime_error("file size");
    auto temporary = path;
    temporary += L".tmp-" + std::to_wstring(GetCurrentProcessId());
    try
    {
        std::ofstream output(temporary, std::ios::binary | std::ios::trunc);
        output.write(bytes.data(),
                     static_cast<std::streamsize>(bytes.size()));
        output.close();
        if (!output || !MoveFileExW(temporary.c_str(), path.c_str(),
                                    MOVEFILE_REPLACE_EXISTING |
                                        MOVEFILE_WRITE_THROUGH))
            throw std::runtime_error("write");
    }
    catch (...)
    {
        std::error_code error;
        std::filesystem::remove(temporary, error);
        throw;
    }
}

void TableData::ApplyOrder()
{
    order.resize(rows.size());
    std::iota(order.begin(), order.end(), size_t{0});
    if (!direction)
        return;
    std::stable_sort(
        order.begin(), order.end(), [this](size_t a, size_t b) {
            int comparison;
            if (sortColumn == 0)
                comparison = a < b ? -1 : a > b ? 1 : 0;
            else
            {
                const auto &left = rows[a][sortColumn - 1];
                const auto &right = rows[b][sortColumn - 1];
                comparison = CompareStringEx(L"uk-UA", 0, left.c_str(), -1,
                                             right.c_str(), -1, nullptr,
                                             nullptr, 0) -
                             CSTR_EQUAL;
            }
            return direction == 1 ? comparison < 0 : comparison > 0;
        });
}
void TableData::Sort(size_t column)
{
    if (column > headers.size())
        throw std::out_of_range("column");
    direction =
        sortColumn == static_cast<int>(column) ? (direction + 1) % 3 : 1;
    sortColumn = static_cast<int>(column);
    ApplyOrder();
}
void TableData::Edit(size_t row, size_t column, std::wstring value)
{
    if (!column || column > headers.size() || row >= rows.size())
        throw std::out_of_range("cell");
    if (value.size() > 4096 || value.find(L'\0') != std::wstring::npos ||
        value.find_first_of(L"\t\r\n") != std::wstring::npos)
        throw std::invalid_argument("cell");
    rows[order[row]][column - 1] = std::move(value);
    ApplyOrder();
}
const std::wstring &TableData::Header(size_t column) const
{
    return headers.at(column);
}
std::wstring TableData::Cell(size_t row, size_t column) const
{
    size_t index = order.at(row);
    return column == 0 ? std::to_wstring(index + 1)
                       : rows[index].at(column - 1);
}
